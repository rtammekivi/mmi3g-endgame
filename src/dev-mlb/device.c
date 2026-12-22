#include <dlfcn.h>
#include <devctl.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include <sys/neutrino.h>
#include <sys/resmgr.h>
#include <sys/slog.h>
#include "trace.h"
#include "options.h"
#include "hal.h"
#include "list.h"
#include "queue.h"
#include "script.h"
#include "strbuf.h"
#include "handler.h"
#include "device.h"

#define DCMD_MLB_RESET			__DION(_DCMD_MISC, 1)
#define DCMD_MLB_GET_CHANNEL	__DIOF(_DCMD_MISC, 1, int)
#define DCMD_MLB_SET_CHANNEL	__DIOT(_DCMD_MISC, 2, int)
#define DCMD_MLB_GET_TYPE		__DIOF(_DCMD_MISC, 3, unsigned char)
#define DCMD_MLB_QUEUE_SIZE		__DIOT(_DCMD_MISC, 5, int)
#define DCMD_MLB_FILTER			__DIOT(_DCMD_MISC, 6, char[200])
#define DCMD_MLB_GET_DELAY		__DIOF(_DCMD_MISC, 7, int)
#define DCMD_MLB_DELAY			__DIOT(_DCMD_MISC, 8, int)
#define DCMD_MLB_BUFFER_SIZE	__DIOT(_DCMD_MISC, 9, int)

#define TYPE_RECEIVER			0x0f
#define TYPE_TRANSMITTER		0xf0
#define TYPE_SYNC				0x44

typedef struct {
	iofunc_ocb_t			hdr;
	iofunc_notify_t			notify[3];
	int						reader;
	int						rcvid;
	void					*lib;
	int						(*init)(TRACE *t);
	int						(*filter)(unsigned len, unsigned char *data);
	unsigned				delay;
	STRBUF					buf;
} OCB;

iofunc_ocb_t *ocbCalloc(resmgr_context_t *ctp, iofunc_attr_t *attr);
void ocbFree(iofunc_ocb_t *ocb);

static iofunc_funcs_t ocb_funcs = {
	_IOFUNC_NFUNCS,
	ocbCalloc,
	ocbFree
};

static iofunc_mount_t io_mount = { 0, 0, 0, 0, &ocb_funcs };

const char *deviceTypeNames[] = {
	"NONE",
	"CTRL_RECEIVER",
	"ASYNC_RECEIVER",
	"SYNC_RECEIVER",
	"UNKNOWN",
	"CTRL_TRANSMITTER",
	"ASYNC_TRANSMITTER",
	"SYNC_TRANSMITTER",
	"UNKNOWN"
};

static DEVICE *devices;
static dispatch_t *dispatch;
static resmgr_connect_funcs_t connect_funcs;
static resmgr_io_funcs_t io_funcs;
static DEVICE common;
static DEVICE debug;
static int coid;

static const char *deviceGetTypeName(unsigned char type)
{
	unsigned i;

	for (i = 1; i <= 8; i++) {
		if (type & 1)
			return deviceTypeNames[i];
		type >>= 1;
	}
	return "UNKNOWN";
}

int deviceInit(void)
{
	unsigned i, n, count;

	count = halGetModuleCount();
	devices = calloc(count, sizeof(DEVICE));
	if (devices == NULL) {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't allocate device structures");
		return -1;
	}
	sprintf(common.path, "%s/common", options.mount);
	common.mod = DEVICE_MODULE_COMMON;
	common.type = 0;
	common.channel = 0xa5a5;
	common.ocbs = NULL;
	common.queue = NULL;
	common.version = halGetVersion();
	sprintf(debug.path, "%s/debug", options.mount);
	debug.mod = DEVICE_MODULE_DEBUG;
	debug.type = 0;
	debug.channel = 0xa5a5;
	debug.ocbs = NULL;
	debug.queue = NULL;
	debug.version = halGetVersion();
	for (i = 0; i < count; i++) {
		sprintf(devices[i].path, "%s/mod%d", options.mount, i);
		devices[i].mod = i;
		devices[i].channel = halGetChannel(i);
		devices[i].type = halGetModuleType(i);
		devices[i].buffer_count = halGetBufferCount(i);
		devices[i].buffer_size = halGetBufferSize(i);
		devices[i].version = halGetVersion();
		devices[i].time = 0;
		devices[i].ocbs = listCreate(sizeof(OCB *), 10);
		devices[i].queue = NULL;
		devices[i].max_size = 0;
		devices[i].max_len = 0;
		devices[i].msg_count = 0;
		devices[i].error_count = 0;
		devices[i].trigger_count = 0;
		devices[i].int_count = 0;
		devices[i].trace = 0;
		TRACE_LOG(_SLOG_INFO, "dev-mlb: [mod: %u] Information:", i);
		TRACE_LOG(_SLOG_INFO, "dev-mlb:   Type:    %s", deviceGetTypeName(devices[i].type));
		TRACE_LOG(_SLOG_INFO, "dev-mlb:   Channel: %04X", devices[i].channel);
		TRACE_LOG(_SLOG_INFO, "dev-mlb:   Buffers: %u|%u", devices[i].buffer_count, devices[i].buffer_size);
	}
	return 0;
}

void deviceDestroy(void)
{
	unsigned i;

	if (common.id != -1) {
		if (resmgr_detach(dispatch, common.id, 0) == -1)
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't detach device '%s'", common.path);
	}
	if (debug.id != -1) {
		if (resmgr_detach(dispatch, debug.id, 0) == -1)
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't detach device '%s'", debug.path);
	}
	if (devices != NULL) {
		for (i = 0; i < halGetModuleCount(); i++) {
			listDestroy(devices[i].ocbs);
			queueDestroy(devices[i].queue);
			if (devices[i].id != -1) {
				if (resmgr_detach(dispatch, devices[i].id, 0) == -1)
					TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't detach device for module %s", devices[i].path);
			}
		}
		free(devices);
		devices = NULL;
	}
}

void deviceNotify(DEVICE *dev)
{
	if (dev != NULL) {
		if (MsgSendPulse(coid, -1, dev->pulse, 0) == -1)
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't send receive pulse ('%s')", strerror(errno));
	}
}

int deviceReply(int wait, int rcvid, unsigned len)
{
	if (wait == 1) {
		if (len == 0) {
			if (MsgError(rcvid, ETIMEDOUT) == -1) {
				TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't report transmission error ('%s')", strerror(errno));
				return -1;
			}
		} else {
			if (MsgReply(rcvid, len, NULL, 0) == -1) {
				TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't report transmission status ('%s')", strerror(errno));
				return -1;
			}
		}
	}
	return 0;
}

static int devicePulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
	DEVICE *dev = handle;
	OCB *ocb;
	MESSAGE *msg;
	unsigned i, count;
	int match;

	if (dev != NULL) {
		count = listGetCount(dev->ocbs);
		for (i = 0; i < count; i++) {
			ocb = *(OCB **)listGet(dev->ocbs, i);
			msg = queueGetReadData(dev->queue, ocb->reader);
			if (msg != NULL) {
				if (ocb->filter != NULL)
					match = ocb->filter(msg->len, msg->data);
				else
					match = 1;
				if (ocb->rcvid != -1) {
					if (match == 1) {
						if (MsgReply(ocb->rcvid, msg->len, msg->data, msg->len) == -1)
							TRACE_LOG(_SLOG_ERROR, "dev-mlb: [mod: %u] Can't reply to pending client ('%s')", dev->mod,
								strerror(errno));
						ocb->rcvid = -1;
					}
					queueReadDone(dev->queue, ocb->reader);
				} else {
					if (match == 1)
						iofunc_notify_trigger(ocb->notify, 1, IOFUNC_NOTIFY_INPUT);
					else
						queueReadDone(dev->queue, ocb->reader);
				}
			}
		}
	}
	return 0;
}

static int ioOpen(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra);
static int ioRead(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *o);
static int ioWrite(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *o);
static int ioClose(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *o);
static int ioNotify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *o);
static int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *o);
static int ioUnblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *o);

int deviceRun(void)
{
	resmgr_attr_t attr;
	dispatch_context_t *ctp;
	unsigned i, n, count;

	count = halGetModuleCount();
	dispatch = dispatch_create();
	if (dispatch == NULL) {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't allocate dispatch handle");
		return -1;
	}
	memset(&attr, 0, sizeof(attr));
	attr.nparts_max = 1;
	attr.msg_max_size = 2048;
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
	connect_funcs.open = ioOpen;
	io_funcs.read = ioRead;
	io_funcs.write = ioWrite;
	io_funcs.notify = ioNotify;
	io_funcs.devctl = ioDevctl;
	io_funcs.close_ocb = ioClose;
	io_funcs.unblock = ioUnblock;
	iofunc_attr_init(&common.attr, S_IFNAM | 0666, NULL, NULL);
	common.attr.mount = &io_mount;
	common.id = resmgr_attach(dispatch, &attr, common.path, _FTYPE_ANY, 0, &connect_funcs, &io_funcs, (void *)&common);
	if (common.id == -1) {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't attach device name '%s'", common.path);
		return -1;
	}
	iofunc_attr_init(&debug.attr, S_IFNAM | 0666, NULL, NULL);
	debug.attr.mount = &io_mount;
	debug.id = resmgr_attach(dispatch, &attr, debug.path, _FTYPE_ANY, 0, &connect_funcs, &io_funcs, (void *)&debug);
	if (debug.id == -1) {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't attach device name '%s'", debug.path);
		return -1;
	}
	for (i = 0; i < count; i++) {
		if (devices[i].type & TYPE_RECEIVER)
			iofunc_attr_init(&devices[i].attr, S_IFNAM | 0444, NULL, NULL);
		else if (devices[i].type & TYPE_TRANSMITTER)
			iofunc_attr_init(&devices[i].attr, S_IFNAM | 0222, NULL, NULL);
		else
			iofunc_attr_init(&devices[i].attr, S_IFNAM | 0444, NULL, NULL);
		devices[i].attr.mount = &io_mount;
		devices[i].id = resmgr_attach(dispatch, &attr, devices[i].path, _FTYPE_ANY, 0, &connect_funcs, &io_funcs,
			(void *)&devices[i]);
		if (devices[i].id == -1) {
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't attach device name '%s'", devices[i].path);
			return -1;
		}
	}
	ctp = dispatch_context_alloc(dispatch);
	for (n = 0; n < halGetModuleCount(); n++)
		devices[n].pulse = pulse_attach(dispatch, MSG_FLAG_ALLOC_PULSE, 0, devicePulse, &devices[n]);
	coid = message_connect(dispatch, MSG_FLAG_SIDE_CHANNEL);
	for (;;) {
		ctp = dispatch_block(ctp);
		if (ctp == NULL) {
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Block error");
			return -1;
		}
		if (dispatch_handler(ctp) == -1) {
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Resource manager dispatch handler error");
			break;
		}
	}
	return 0;
}

static void deviceCommand(char *cmd, char *args, void *arg)
{
	unsigned value;

	if (cmd != NULL && args != NULL) {
		if (strcmp("enableTrace", cmd) == 0) {
			value = scriptGetUnsigned(args);
			if (value < halGetModuleCount()) {
				devices[value].trace = 1;
				TRACE_LOG(_SLOG_INFO, "dev-mlb: [mod %u] Trace enabled", value);
			}
		} else if (strcmp("disableTrace", cmd) == 0) {
			value = scriptGetUnsigned(args);
			if (value < halGetModuleCount()) {
				devices[value].trace = 0;
				TRACE_LOG(_SLOG_INFO, "dev-mlb: [mod %u] Trace disabled", value);
			}
		} else if (strcmp("traceChannel", cmd) == 0) {
			if (scriptGetUnsigned(args) == 1) {
				traceSetChannel(TRACE_DEFAULT, 1);
				TRACE_LOG(_SLOG_INFO, "dev-mlb: Trace channel set to PRINTF");
			} else {
				traceSetChannel(TRACE_DEFAULT, 0);
				TRACE_LOG(_SLOG_INFO, "dev-mlb: Trace channel set to SLOG");
			}
		} else if (strcmp("verbose", cmd) == 0) {
			value = scriptGetUnsigned(args);
			traceSetLevel(TRACE_DEFAULT, value);
			TRACE_LOG(_SLOG_INFO, "dev-mlb: Trace level set to %u", value);
		} else if (strcmp("reset", cmd) == 0) {
			handlerReset();
		} else if (strcmp("resetInic", cmd) == 0) {
			halResetInic();
		} else if (strcmp("resetCore", cmd) == 0) {
			halResetCore();
		} else {
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Unknown command '%s'", cmd);
		}
	}
}

iofunc_ocb_t *ocbCalloc(resmgr_context_t *ctp, iofunc_attr_t *attr)
{
	DEVICE *dev = (DEVICE *)attr;
	OCB *ocb;

	if (dev != NULL) {
		ocb = calloc(1, sizeof(OCB));
		if (ocb != NULL) {
			ocb->lib = NULL;
			IOFUNC_NOTIFY_INIT(ocb->notify);
			ocb->rcvid = -1;
			ocb->reader = -1;
			ocb->init = NULL;
			ocb->delay = 0;
			ocb->filter = NULL;
			strbufInit(&ocb->buf);
			if (dev->ocbs != NULL)
				*(OCB **)listAdd(dev->ocbs) = ocb;
			return &ocb->hdr;
		}
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't allocate OCB structure");
	}
	return NULL;
}

void ocbFree(iofunc_ocb_t *o)
{
	OCB *ocb = (OCB *)o;
	OCB **entry;
	DEVICE *dev;
	unsigned i;

	if (ocb != NULL) {
		dev = (DEVICE *)ocb->hdr.attr;
		if (dev->ocbs != NULL) {
			for (i = 0; i < listGetCount(dev->ocbs); i++) {
				entry = listGet(dev->ocbs, i);
				if (entry != NULL && *entry == ocb) {
					listRemove(dev->ocbs, i);
					break;
				}
			}
		}
		queueDestroyReader(dev->queue, ocb->reader);
		if (ocb->lib != NULL) {
			if (dlclose(ocb->lib) != 0)
				TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't close library");
		}
		strbufDestroy(&ocb->buf);
		free(ocb);
	}
}

static int ioClose(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *o)
{
	OCB *ocb = (OCB *)o;

	if (ocb != NULL) {
		iofunc_notify_remove(ctp, ocb->notify);
		if (ocb->rcvid != -1) {
			if (MsgReply(ocb->rcvid, 0, NULL, 0) == -1)
				TRACE_LOG(_SLOG_ERROR, "dev-mlb: Close: Can't unblock pending client ('%s')", strerror(errno));
			ocb->rcvid = -1;
		}
		ocbFree(&ocb->hdr);
	}
	return 0;
}

static int ioOpen(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	if (handle == NULL)
		return ENOSYS;
	return iofunc_open_default(ctp, msg, (iofunc_attr_t *)handle, extra);
}

static int ioRead(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *o)
{
	OCB *ocb = (OCB *)o;
	DEVICE *dev, *d;
	MESSAGE *m;
	int ret = ENOSYS;
	int nonblock, match, n, nbytes;
	unsigned i, size, free;

	if (ctp != NULL && msg != NULL && ocb != NULL) {
		dev = (DEVICE *)ocb->hdr.attr;
		ret = iofunc_read_verify(ctp, msg, &ocb->hdr, &nonblock);
		if (ret == EOK) {
			ret = ENOSYS;
			if ((msg->i.xtype & _IO_XTYPE_MASK) == _IO_XTYPE_NONE) {
				if (dev->mod == DEVICE_MODULE_DEBUG) {
					if (ocb->buf.data != NULL) {
						n = ocb->buf.len - ocb->hdr.offset;
					} else {
						strbufPrintf(&ocb->buf, "MLB driver information:\n");
						strbufPrintf(&ocb->buf, "  Core version:   %08X\n", halGetVersion());
						strbufPrintf(&ocb->buf, "  Core date code: %08X\n", halGetDateCode());
						strbufPrintf(&ocb->buf, "  INT counter:    %u\n", halGetIntCount());
						for (i = 0; i < halGetModuleCount(); i++) {
							d = &devices[i];
							if (d != NULL) {
								size = 0;
								free = 0;
								if (d->queue != NULL) {
									queueLock(d->queue);
									size = queueGetMaxSize(d->queue) - sizeof(MESSAGE);
									free = queueGetFree(d->queue);
									queueUnlock(d->queue);
								}
								strbufPrintf(&ocb->buf, "  Module %u (%s)\n", i, deviceGetTypeName(devices[i].type));
								strbufPrintf(&ocb->buf, "    Channel:               0x%X\n", d->channel);
								strbufPrintf(&ocb->buf, "    HW buffer (cnt|len):   %u|%u\n", d->buffer_count,
									d->buffer_size);
								strbufPrintf(&ocb->buf, "    HW counter (err|msg):  %u|%u\n",
									halGetDebug2(d->mod) >> 16, halGetDebug2(d->mod) & 0xffff);
								strbufPrintf(&ocb->buf, "    HW debug:              0x%08X\n", halGetDebug1(d->mod));
								strbufPrintf(&ocb->buf, "    INT counter:           %u\n", d->int_count);
								if (d->queue != NULL) {
									strbufPrintf(&ocb->buf, "    Trigger counter:       %u\n", d->trigger_count);
									strbufPrintf(&ocb->buf, "    Msgs (err|cnt|size):   %u|%u|%u\n", d->error_count,
										d->msg_count, d->max_len);
									strbufPrintf(&ocb->buf, "    Queue (free|size|max): %u|%u|%u\n", free, size,
										d->max_size);
								}
							}
						}
						strbufPrintf(&ocb->buf, "Information end\n");
						n = ocb->buf.len;
					}
					nbytes = n;
					nbytes = nbytes > msg->i.nbytes ? msg->i.nbytes : nbytes;
					_IO_SET_READ_NBYTES(ctp, nbytes);
					if (nbytes > 0) {
						SETIOV(ctp->iov, ocb->buf.data + ocb->hdr.offset, nbytes);
						ocb->hdr.offset += nbytes;
					}
					if (nbytes != 0)
						ret = _RESMGR_NPARTS(1);
					else
						ret = _RESMGR_NPARTS(0);
				} else if ((dev->type & TYPE_RECEIVER) && dev->queue != NULL) {
					for (;;) {
						m = queueGetReadData(dev->queue, ocb->reader);
						if (m == NULL) {
							if (nonblock == 0) {
								ocb->rcvid = ctp->rcvid;
								ret = _RESMGR_NOREPLY;
							} else {
								ret = EAGAIN;
							}
							break;
						}
						match = 1;
						if (ocb->filter != NULL)
							match = ocb->filter(m->len, m->data);
						if (match != 1) {
							queueReadDone(dev->queue, ocb->reader);
							continue;
						}
						if (m->len > msg->i.nbytes) {
							ret = ENOMEM;
						} else {
							if (MsgReply(ctp->rcvid, m->len, m->data, m->len) == -1)
								TRACE_LOG(_SLOG_ERROR, "dev-mlb: [mod: %u] Read: Can't reply to pending client ('%s')",
									dev->mod, strerror(errno));
							queueReadDone(dev->queue, ocb->reader);
							ret = _RESMGR_NOREPLY;
						}
						break;
					}
				}
			}
			if (msg->i.nbytes > 0)
				dev->attr.flags |= IOFUNC_ATTR_ATIME;
		}
	}
	return ret;
}

static int ioWrite(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *o)
{
	OCB *ocb = (OCB *)o;
	DEVICE *dev;
	SCRIPT *script;
	MESSAGE *m;
	unsigned char *data;
	char *line;
	int ret = ENOSYS;
	int nonblock, match;

	if (ctp != NULL && msg != NULL && ocb != NULL) {
		dev = (DEVICE *)ocb->hdr.attr;
		ret = iofunc_write_verify(ctp, msg, &ocb->hdr, &nonblock);
		if (ret == EOK) {
			ret = ENOSYS;
			if ((msg->i.xtype & _IO_XTYPE_MASK) == _IO_XTYPE_NONE) {
				if (dev->mod == DEVICE_MODULE_DEBUG) {
					if (msg->i.nbytes > 0) {
						script = scriptCreate(msg->i.nbytes + 1);
						if (script != NULL) {
							line = scriptGetLine(script);
							if (resmgr_msgread(ctp, line, msg->i.nbytes, sizeof(msg->i)) != -1) {
								line[msg->i.nbytes] = '\n';
								scriptExecLine(script, deviceCommand);
							}
							scriptDestroy(script);
						}
						_IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
						ret = EOK;
					}
				} else if ((dev->type & TYPE_TRANSMITTER) && dev->queue != NULL) {
					if (msg->i.nbytes > 0) {
						if (msg->i.nbytes > dev->max_size)
							TRACE_LOG(_SLOG_WARNING,
								"dev-mlb: [mod %u] Unexpected message length written (len: %u, max: %u bytes)",
								dev->mod, msg->i.nbytes, dev->max_size);
						m = queueGetWriteDataExt(dev->queue, msg->i.nbytes + sizeof(MESSAGE));
						if (m != NULL) {
							data = m->data;
							m->delay = ocb->delay;
							m->len = msg->i.nbytes;
							if (resmgr_msgread(ctp, data, msg->i.nbytes, sizeof(msg->i)) == -1) {
								TRACE_LOG(_SLOG_ERROR, "dev-mlb: [mod %u] Can't read client data ('%s')", dev->mod,
									strerror(errno));
							} else {
								match = 1;
								if (ocb->filter != NULL)
									match = ocb->filter(m->len, data);
								if (match == 1) {
									if (nonblock != 0) {
										m->wait = 0;
										m->rcvid = -1;
										_IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
										ret = EOK;
									} else {
										m->wait = 1;
										m->rcvid = ctp->rcvid;
										ret = _RESMGR_NOREPLY;
									}
									queueWriteDone(dev->queue);
									handlerTrigger(dev->mod);
								}
							}
						} else {
							ret = ENOMEM;
						}
					} else {
						ret = EMSGSIZE;
					}
				}
			}
		}
		if (msg->i.nbytes > 0 && ret == EOK)
			dev->attr.flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
	}
	return ret;
}

static int ioNotify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *o)
{
	OCB *ocb = (OCB *)o;
	DEVICE *dev;
	int trig;

	if (msg != NULL && ocb != NULL) {
		dev = (DEVICE *)ocb->hdr.attr;
		trig = _NOTIFY_COND_OUTPUT;
		if (msg->i.flags & _NOTIFY_COND_INPUT) {
			if (queueIsEmpty(dev->queue, ocb->reader) == 0)
				trig |= _NOTIFY_COND_INPUT;
		}
		return iofunc_notify(ctp, msg, ocb->notify, trig, NULL, NULL);
	}
	return ENOSYS;
}

static int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *o)
{
	OCB *ocb = (OCB *)o;
	DEVICE *dev;
	void *data;
	int ret = ENOSYS;
	int nbytes;
	unsigned size;

	if (ctp != NULL && msg != NULL && ocb != NULL) {
		dev = (DEVICE *)ocb->hdr.attr;
		ret = iofunc_devctl_default(ctp, msg, &ocb->hdr);
		if (ret == _RESMGR_DEFAULT) {
			nbytes = 0;
			data = _DEVCTL_DATA(msg->i);
			ret = EOK;
			if (dev->mod == DEVICE_MODULE_COMMON) {
				switch (msg->i.dcmd) {
				case DCMD_MLB_RESET:
					handlerReset();
					break;
				case DCMD_MLB_GET_CHANNEL:
					*(unsigned *)data = dev->channel;
					nbytes = sizeof(unsigned);
					break;
				case DCMD_MLB_GET_TYPE:
					*(unsigned char *)data = dev->type;
					nbytes = sizeof(unsigned char);
					break;
				default:
					ret = ENOSYS;
					break;
				}
			} else if (dev->mod == DEVICE_MODULE_DEBUG) {
				switch (msg->i.dcmd) {
				case DCMD_MLB_GET_CHANNEL:
					*(unsigned *)data = dev->channel;
					nbytes = sizeof(unsigned);
					break;
				case DCMD_MLB_GET_TYPE:
					*(unsigned char *)data = dev->type;
					nbytes = sizeof(unsigned char);
					break;
				default:
					ret = ENOSYS;
					break;
				}
			} else {
				switch ((unsigned)msg->i.dcmd) {
				case DCMD_MLB_DELAY:
					ocb->delay = *(unsigned *)data;
					break;
				case DCMD_MLB_SET_CHANNEL:
					if (dev->channel != *(unsigned *)data) {
						dev->channel = *(unsigned *)data;
						halSetChannel(dev->mod, dev->channel);
						TRACE_LOG(_SLOG_INFO, "dev-mlb: [mod: %u] Channel identifier changed to 0x%X", dev->mod,
							dev->channel);
					}
					break;
				case DCMD_MLB_GET_CHANNEL:
					*(unsigned *)data = dev->channel;
					nbytes = sizeof(unsigned);
					break;
				case DCMD_MLB_GET_TYPE:
					*(unsigned char *)data = dev->type;
					nbytes = sizeof(unsigned char);
					break;
				case DCMD_MLB_QUEUE_SIZE:
				case DCMD_MLB_BUFFER_SIZE:
					if (dev->type & ~TYPE_SYNC) {
						size = (*(unsigned *)data + 3) / 4 * 4;
						dev->max_size = dev->max_size >= size ? dev->max_size : size;
						if (dev->queue == NULL) {
							dev->queue = queueCreate(5, dev->max_size + sizeof(MESSAGE), options.queue_elements);
							if (dev->queue == NULL) {
								TRACE_LOG(_SLOG_ERROR, "dev-mlb: [mod: %u] Can't create queue", dev->mod);
								ret = ENOSYS;
							} else if (handlerStart(dev) != 0) {
								TRACE_LOG(_SLOG_ERROR, "dev-mlb: [mod: %u] Can't start thread", dev->mod);
								ret = ENOSYS;
							} else {
								TRACE_LOG(_SLOG_INFO, "dev-mlb: [mod: %u] Queue (size: %u) and thread created", dev->mod,
									dev->max_size);
							}
						} else {
							TRACE_LOG(_SLOG_INFO, "dev-mlb: [mod: %u] Max queue size set to %u", dev->mod,
								dev->max_size);
						}
						if (ret == EOK) {
							if ((dev->type & TYPE_RECEIVER) && ocb->reader == -1)
								ocb->reader = queueCreateReader(dev->queue);
						}
					} else {
						TRACE_LOG(_SLOG_INFO, "dev-mlb: [mod: %u] Sync info (%04X)", dev->mod, halReadWord(dev->mod));
					}
					break;
				case DCMD_MLB_FILTER:
				{
					DEVICE *d = (DEVICE *)ocb->hdr.attr;

					if (ocb->lib != NULL) {
						if (dlclose(ocb->lib) != 0)
							TRACE_LOG(_SLOG_ERROR, "dev-mlb: [mod: %u] Can't close library", d->mod);
						ocb->init = NULL;
						ocb->filter = NULL;
					}
					ocb->lib = dlopen(data, RTLD_LAZY);
					if (ocb->lib == NULL) {
						TRACE_LOG(_SLOG_ERROR, "dev-mlb: [mod: %u] Can't open filter library '%s' (%s)", d->mod,
							(char *)data, dlerror());
						ret = ENOSYS;
					} else {
						ocb->init = dlsym(ocb->lib, "filterInit");
						if (ocb->init == NULL)
							TRACE_LOG(_SLOG_ERROR,
								"dev-mlb: [mod: %u] 'filterInit' function in library '%s' not found\n", d->mod,
								(char *)data);
						if (d->type & TYPE_RECEIVER) {
							ocb->filter = dlsym(ocb->lib, "filterRcvData");
							if (ocb->filter == NULL)
								TRACE_LOG(_SLOG_WARNING,
									"dev-mlb: [mod: %u] 'filterRcvData' function in library '%s' not found\n", d->mod,
									(char *)data);
						} else {
							ocb->filter = dlsym(ocb->lib, "filterTraData");
							if (ocb->filter == NULL)
								TRACE_LOG(_SLOG_WARNING,
									"dev-mlb: [mod: %u] 'filterTraData' function in library '%s' not found\n", d->mod,
									(char *)data);
						}
						if (ocb->init == NULL) {
							if (dlclose(ocb->lib) != 0)
								TRACE_LOG(_SLOG_ERROR, "dev-mlb: [mod: %u] Can't close library", d->mod);
							ocb->init = NULL;
							ocb->filter = NULL;
							ocb->lib = NULL;
							ret = ENOSYS;
						} else {
							TRACE_LOG(_SLOG_INFO, "dev-mlb: [mod: %u] Filter library '%s' loaded", d->mod,
								(char *)data);
							ocb->init(TRACE_DEFAULT);
						}
					}
					break;
				}
				case DCMD_MLB_GET_DELAY:
					*(unsigned char *)data = ocb->delay;
					nbytes = sizeof(unsigned);
					break;
				default:
					ret = ENOSYS;
					break;
				}
			}
			if (ret == EOK) {
				memset(&msg->o, 0, sizeof(msg->o));
				msg->o.ret_val = ret;
				msg->o.nbytes = nbytes;
				ret = _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + nbytes);
			}
		}
	}
	return ret;
}

static int ioUnblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *o)
{
	OCB *ocb = (OCB *)o;
	int ret = _RESMGR_DEFAULT;

	if (ocb != NULL) {
		ret = iofunc_unblock_default(ctp, msg, &ocb->hdr);
		if (ret == _RESMGR_DEFAULT) {
			if (ocb->rcvid != -1) {
				ocb->rcvid = -1;
				ret = EINTR;
			}
		}
	}
	return ret;
}
