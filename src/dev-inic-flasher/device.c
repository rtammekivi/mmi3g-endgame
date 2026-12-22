#include <devctl.h>
#include <dlfcn.h>
#include <limits.h>
#include <unistd.h>
#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include <sys/neutrino.h>
#include <sys/resmgr.h>
#include "trace.h"
#include "options.h"
#include "strbuf.h"
#include "flash.h"
#include "device.h"

#define DCMD_FLASHER_START		__DION(_DCMD_MISC, 1)
#define DCMD_FLASHER_STOP		__DION(_DCMD_MISC, 2)
#define DCMD_FLASHER_PROGRAM	__DION(_DCMD_MISC, 3)
#define DCMD_FLASHER_LOAD		__DIOT(_DCMD_MISC, 4, char[200])
#define DCMD_FLASHER_PROGRESS	__DIOTF(_DCMD_MISC, 5, unsigned char)

typedef struct {
	iofunc_ocb_t			hdr;
	STRBUF					buf;
	int						rcvid;
	unsigned char			progress;
} OCB;

typedef struct {
	iofunc_attr_t			attr;
	iofunc_notify_t			notify[3];
	int						pulse;
	char					path[100];
	void					*lib;
	int						id;
	FLASH					flash;
	FLASH_FUNCS				funcs;
	void					(*setTraceInstance)(Trace *trace);
	OCB						*ocb;
} DEVICE;

static int loadLibrary(DEVICE *device, const char *name);
static int pulseHandler(message_context_t *ctp, int code, unsigned flags, void *handle);
static iofunc_ocb_t *ocbCalloc(resmgr_context_t *ctp, iofunc_attr_t *attr);
static void ocbFree(iofunc_ocb_t *ocb);
static int ioCloseOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *o);
static int ioOpen(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra);
static int ioRead(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *o);
static int ioWrite(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *o);
static int ioNotify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *o);
static int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *o);
static int ioUnblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *o);

static struct {
	unsigned				nfuncs;
	iofunc_ocb_t			*(*ocb_calloc)(resmgr_context_t *ctp, iofunc_attr_t *attr);
	void					(*ocb_free)(iofunc_ocb_t *ocb);
} ocb_funcs = {
	2,
	ocbCalloc,
	ocbFree
};

static iofunc_mount_t io_mount = { 0, 0, 0, 0, (iofunc_funcs_t *)&ocb_funcs };

static dispatch_t *dispatch;
static int coid;
static resmgr_connect_funcs_t connect_funcs;
static resmgr_io_funcs_t io_funcs;
static DEVICE device;

int deviceInit(void)
{
	int ret = 1;

	IOFUNC_NOTIFY_INIT(device.notify);
	sprintf(device.path, "/dev/inic/flasher");
	device.lib = NULL;
	device.ocb = NULL;
	if (loadLibrary(&device, options.library) == 0) {
		device.setTraceInstance(TRACE_DEFAULT);
		if (flashInit(&device.flash, &device.funcs) == 0)
			ret = 0;
	}
	return ret;
}

int deviceRun(void)
{
	resmgr_attr_t attr;
	dispatch_context_t *ctp;

	dispatch = dispatch_create();
	if (dispatch == NULL) {
		TRACE_ERROR("Unable to allocate dispatch handle");
		return 1;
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
	io_funcs.close_ocb = ioCloseOcb;
	io_funcs.unblock = ioUnblock;
	iofunc_attr_init(&device.attr, S_IFNAM | 0666, NULL, NULL);
	device.attr.mount = &io_mount;
	device.id = resmgr_attach(dispatch, &attr, device.path, _FTYPE_ANY, 0, &connect_funcs, &io_funcs, &device.attr);
	if (device.id == -1) {
		TRACE_ERROR("Unable to attach device name '%s'", device.path);
		return 1;
	}
	ctp = dispatch_context_alloc(dispatch);
	device.pulse = pulse_attach(dispatch, MSG_FLAG_ALLOC_PULSE, 0, pulseHandler, &device);
	coid = message_connect(dispatch, MSG_FLAG_SIDE_CHANNEL);
	while (1) {
		ctp = dispatch_block(ctp);
		if (ctp == NULL) {
			TRACE_ERROR("Block error");
			return 1;
		}
		dispatch_handler(ctp);
	}
}

int deviceDestroy(void)
{
	flashDeinit(&device.flash);
	if (device.id != -1) {
		if (resmgr_detach(dispatch, device.id, 0) == -1)
			TRACE_ERROR("Unable to detach device '%s'", device.path);
	}
	if (device.lib != NULL)
		dlclose(device.lib);
	return 0;
}

static int loadLibrary(DEVICE *device, const char *name)
{
	int ret = 0;

	if (device == NULL) {
		TRACE_ERROR("Resmgr: resmgrLoadLibrary NULL ptr access to pDevice!");
		ret = 1;
	} else {
		if (device->lib != NULL)
			dlclose(device->lib);
		if (name != NULL)
			device->lib = dlopen(name, RTLD_LAZY);
		if (device->lib == NULL) {
			TRACE_ERROR("Unable to open filter library '%s' (%s)", name, dlerror());
			ret = 1;
		} else {
			TRACE_INFO("Filter library '%s' loaded", name);
			device->setTraceInstance = dlsym(device->lib, "setTraceInstance");
			if (device->setTraceInstance == NULL) {
				TRACE_ERROR("Cannot find 'setTraceInstance' function in library");
				ret = 1;
			}
			device->funcs.init = dlsym(device->lib, "init");
			if (device->funcs.init == NULL) {
				TRACE_ERROR("Cannot find 'init' function in library");
				ret = 1;
			}
			device->funcs.deinit = dlsym(device->lib, "deinit");
			if (device->funcs.deinit == NULL) {
				TRACE_ERROR("Cannot find 'deinit' function in library");
				ret = 1;
			}
			device->funcs.setResetPin = dlsym(device->lib, "setResetPin");
			if (device->funcs.setResetPin == NULL) {
				TRACE_ERROR("Cannot find 'setResetPin' function in library");
				ret = 1;
			}
			device->funcs.setBootPin = dlsym(device->lib, "setBootPin");
			if (device->funcs.setBootPin == NULL) {
				TRACE_ERROR("Cannot find 'setBootPin' function in library");
				ret = 1;
			}
			device->funcs.i2cWrite = dlsym(device->lib, "i2cWrite");
			if (device->funcs.i2cWrite == NULL) {
				TRACE_ERROR("Cannot find 'i2cWrite' function in library");
				ret = 1;
			}
			device->funcs.i2cRead = dlsym(device->lib, "i2cRead");
			if (device->funcs.i2cRead == NULL) {
				TRACE_ERROR("Cannot find 'i2cRead' function in library");
				ret = 1;
			}
			device->funcs.attachInterrupt = dlsym(device->lib, "attachInterrupt");
			if (device->funcs.attachInterrupt == NULL) {
				TRACE_ERROR("Cannot find 'attachInterrupt' function in library");
				ret = 1;
			}
			device->funcs.detachInterrupt = dlsym(device->lib, "detachInterrupt");
			if (device->funcs.detachInterrupt == NULL) {
				TRACE_ERROR("Cannot find 'detachInterrupt' function in library");
				ret = 1;
			}
			device->funcs.waitForInterrupt = dlsym(device->lib, "waitForInterrupt");
			if (device->funcs.waitForInterrupt == NULL) {
				TRACE_ERROR("Cannot find 'waitForInterrupt' function in library");
				ret = 1;
			}
			device->funcs.clearInterrupt = dlsym(device->lib, "clearInterrupt");
			if (device->funcs.clearInterrupt == NULL) {
				TRACE_ERROR("Cannot find 'clearInterrupt' function in library");
				ret = 1;
			}
			if (ret == 1) {
				dlclose(device->lib);
				device->lib = NULL;
			}
		}
	}
	return ret;
}

static int pulseHandler(message_context_t *ctp, int code, unsigned flags, void *handle)
{
	DEVICE *device = handle;
	volatile io_devctl_t *msg;
	unsigned progress;
	FLASH_STATE state;

	state = flashProgram(&device->flash);
	if (state != FLASH_DONE && state != FLASH_FAILED) {
		if (MsgSendPulse(coid, -1, device->pulse, 0) == -1)
			TRACE_ERROR("Unable to send pulse (%s)", strerror(errno));
	}
	if (device->ocb != NULL) {
		progress = flashProgress(&device->flash);
		if (device->ocb->progress <= progress && device->ocb->rcvid != -1) {
			msg = calloc(1, sizeof(*msg));
			if (msg != NULL) {
				memset((void *)&msg->o, 0, sizeof(msg->o));
				msg->o.ret_val = EOK;
				msg->o.nbytes = sizeof(unsigned char);
				*(unsigned char *)_DEVCTL_DATA(msg->o) = progress;
				MsgReply(device->ocb->rcvid, EOK, (void *)msg, sizeof(msg->o) + msg->o.nbytes);
				device->ocb->rcvid = -1;
				free((void *)msg);
			}
		}
	}
	return 0;
}

static iofunc_ocb_t *ocbCalloc(resmgr_context_t *ctp, iofunc_attr_t *attr)
{
	OCB *ocb;

	ocb = calloc(1, sizeof(OCB));
	if (ocb == NULL) {
		TRACE_ERROR("Unable to allocate OCB structure");
		return NULL;
	}
	strbufInit(&ocb->buf);
	ocb->progress = 0;
	ocb->rcvid = -1;
	((DEVICE *)attr)->ocb = ocb;
	return &ocb->hdr;
}

static void ocbFree(iofunc_ocb_t *o)
{
	OCB *ocb = (OCB *)o;

	strbufDestroy(&ocb->buf);
	free(ocb);
}

static int ioCloseOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *o)
{
	OCB *ocb = (OCB *)o;
	DEVICE *device;

	if (ocb != NULL) {
		device = (DEVICE *)ocb->hdr.attr;
		iofunc_notify_remove(ctp, device->notify);
		flashStop(&device->flash);
		if (ocb->rcvid != -1) {
			MsgError(ocb->rcvid, ENOSYS);
			ocb->rcvid = -1;
		}
		ocbFree(&ocb->hdr);
		device->ocb = NULL;
	}
	return EOK;
}

static int ioOpen(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	return iofunc_open_default(ctp, msg, handle, extra);
}

static int ioRead(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *o)
{
	int status;

	status = iofunc_read_verify(ctp, msg, o, NULL);
	if (status != EOK)
		return status;
	return ENOSYS;
}

static int ioWrite(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *o)
{
	int status;

	status = iofunc_write_verify(ctp, msg, o, NULL);
	if (status != EOK)
		return status;
	return ENOSYS;
}

static int ioNotify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *o)
{
	DEVICE *device = (DEVICE *)((OCB *)o)->hdr.attr;
	int trig;

	trig = _NOTIFY_COND_OUTPUT;
	if (msg->i.flags & _NOTIFY_COND_INPUT)
		trig |= _NOTIFY_COND_INPUT;
	return iofunc_notify(ctp, msg, device->notify, trig, NULL, NULL);
}

static int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *o)
{
	OCB *ocb = (OCB *)o;
	DEVICE *device = (DEVICE *)ocb->hdr.attr;
	unsigned char *data;
	unsigned progress;
	int nbytes;
	int status;

	status = iofunc_devctl_default(ctp, msg, o);
	if (status != _RESMGR_DEFAULT)
		return status;
	nbytes = 0;
	status = EOK;
	data = _DEVCTL_DATA(msg->i);
	switch (msg->i.dcmd) {
	case DCMD_FLASHER_START:
		if (flashStart(&device->flash) != 0)
			status = ENOSYS;
		break;
	case DCMD_FLASHER_STOP:
		flashStop(&device->flash);
		break;
	case DCMD_FLASHER_PROGRAM:
		if (MsgSendPulse(coid, -1, device->pulse, 0) == -1) {
			TRACE_ERROR("Unable to send pulse (%s)", strerror(errno));
			status = ENOSYS;
		}
		break;
	case DCMD_FLASHER_LOAD:
		if (flashLoad(&device->flash, (char *)data) != 0)
			status = ENOSYS;
		break;
	case DCMD_FLASHER_PROGRESS:
		progress = flashProgress(&device->flash);
		ocb->progress = *data;
		if (ocb->progress > progress) {
			ocb->rcvid = ctp->rcvid;
			status = _RESMGR_NOREPLY;
		} else {
			*data = progress;
			nbytes = sizeof(unsigned char);
		}
		break;
	default:
		status = ENOSYS;
		break;
	}
	if (status == EOK) {
		memset(&msg->o, 0, sizeof(msg->o));
		msg->o.ret_val = status;
		msg->o.nbytes = nbytes;
		SETIOV(ctp->iov, &msg->o, sizeof(msg->o) + nbytes);
		status = _RESMGR_NPARTS(1);
	}
	return status;
}

static int ioUnblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *o)
{
	OCB *ocb = (OCB *)o;
	DEVICE *device = (DEVICE *)ocb->hdr.attr;
	int status;

	status = iofunc_unblock_default(ctp, msg, o);
	if (status == _RESMGR_DEFAULT) {
		flashStop(&device->flash);
		if (ocb->rcvid != -1) {
			ocb->rcvid = -1;
			status = EINTR;
		}
	}
	return status;
}
