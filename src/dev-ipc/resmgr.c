#include <stdlib.h>
#include <devctl.h>
#include <sys/neutrino.h>
#include <unistd.h>
#include "channel.h"
#include "options.h"
#include "script.h"
#include "stats.h"
#include "trace.h"
#include "watchdog.h"

#define DCMD_IPC_GETPRIORITY __DIOF(_DCMD_MISC, 1, unsigned char)
#define DCMD_IPC_SETPRIORITY __DIOT(_DCMD_MISC, 2, unsigned char)
#define DCMD_IPC_ON __DION(_DCMD_MISC, 3)
#define DCMD_IPC_OFF __DION(_DCMD_MISC, 4)
#define DCMD_IPC_CLIENTS __DIOF(_DCMD_MISC, 5, unsigned)
#define DCMD_IPC_MAXSIZE __DIOF(_DCMD_MISC, 6, unsigned)
#define DCMD_IPC_SETMODE __DIOT(_DCMD_MISC, 7, unsigned char)

#define MAX_DATA 0xfe

extern resmgr_connect_funcs_t connectFuncs __asm__("d_08052120");
extern resmgr_io_funcs_t ioFuncs __asm__("d_08052144");

void flowUpdate(unsigned char id) __asm__("FUN_080425e0");
void handlerSort(void) __asm__("FUN_08046660");
unsigned statisticsPrint(client_t *ocb) __asm__("FUN_0804b900");

int watchdogPulse(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_08049480");
int clientsPulse(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_08049620");
int channelRead(int rcvid, unsigned nbytes, channel_t *ch, int reader) __asm__("FUN_08049c60");
int receivePulse(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_08049e60");
client_t *clientCreate(resmgr_context_t *ctp, channel_t *ch) __asm__("FUN_08049f00");
void clientDestroy(client_t *client) __asm__("FUN_0804a0a0");
int ioClose(resmgr_context_t *ctp, void *reserved, client_t *client) __asm__("FUN_0804a200");
int ioOpen(resmgr_context_t *ctp, io_open_t *msg, channel_t *ch, void *extra) __asm__("FUN_0804a340");
int ioRead(resmgr_context_t *ctp, io_read_t *msg, client_t *client) __asm__("FUN_0804a380");
int ioWrite(resmgr_context_t *ctp, io_write_t *msg, client_t *client) __asm__("FUN_0804a520");
int ioNotify(resmgr_context_t *ctp, io_notify_t *msg, client_t *client) __asm__("FUN_0804a7e0");
int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, client_t *client) __asm__("FUN_0804a920");
int ioUnblock(resmgr_context_t *ctp, io_pulse_t *msg, client_t *client) __asm__("FUN_0804ab40");

int watchdogPulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    channel_t *ch = handle;
    client_t *client;
    unsigned i;

    if (ch != NULL) {
        iofunc_notify_trigger(ch->notify, 1, IOFUNC_NOTIFY_INPUT);
        channelLock();
        for (i = 0; i < listCount(ch->clients); i++) {
            client = *(client_t **)listGet(ch->clients, i);
            if (client->rcvid != -1) {
                if (MsgReply(client->rcvid, watchdogGetElapsed(), NULL, 0) == -1)
                    TRACE_ERROR("dev-mlb: Can't reply watchdog reason ('%s')", strerror(errno));
                watchdogClearElapsed();
                client->rcvid = -1;
            }
        }
        channelUnlock();
    }
    return 0;
}

int clientsPulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    channel_t *ch = handle;

    if (ch != NULL)
        iofunc_notify_trigger(ch->notify, 1, IOFUNC_NOTIFY_OBAND);
    return 0;
}

int resmgrRun(void)
{
    options_t *options = optionsGet();
    int ok = 1;
    resmgr_attr_t attr;
    unsigned i, n;
    dispatch_context_t *ctp;

    for (i = 0; i < options->channels + 2; i++)
        channels[i].resmgrId = -1;
    dispatch = dispatch_create();
    if (dispatch == NULL) {
        TRACE_ERROR("dev-ipc: Can't allocate dispatch handle");
        ok = 0;
    } else {
        memset(&attr, 0, sizeof(attr));
        attr.nparts_max = 1;
        attr.msg_max_size = 2048;
        iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connectFuncs, _RESMGR_IO_NFUNCS, &ioFuncs);
        connectFuncs.open = ioOpen;
        ioFuncs.read = ioRead;
        ioFuncs.write = ioWrite;
        ioFuncs.notify = ioNotify;
        ioFuncs.devctl = ioDevctl;
        ioFuncs.close_ocb = ioClose;
        ioFuncs.unblock = ioUnblock;
        debugChannel.resmgrId = resmgr_attach(dispatch, &attr, debugChannel.name, _FTYPE_ANY, 0, &connectFuncs,
                                              &ioFuncs, &debugChannel);
        if (debugChannel.resmgrId == -1) {
            TRACE_ERROR("dev-ipc: Can't attach device '%s'", debugChannel.name);
            ok = 0;
        }
        for (i = 0; i < options->channels + 2; i++) {
            channels[i].resmgrId = resmgr_attach(dispatch, &attr, channels[i].name, _FTYPE_ANY, 0, &connectFuncs,
                                                 &ioFuncs, &channels[i]);
            if (channels[i].resmgrId == -1) {
                TRACE_ERROR("dev-ipc: Can't attach device '%s'", channels[i].name);
                ok = 0;
                break;
            }
        }
        stats.loopTime = (unsigned)(ClockCycles() >> CLOCKCYCLES_INCR_BIT) - stats.startTime;
        if (ok == 1) {
            ctp = dispatch_context_alloc(dispatch);
            n = 2;
            channels[1].pulseCode = pulse_attach(dispatch, MSG_FLAG_ALLOC_PULSE, 0, watchdogPulse, &channels[1]);
            while (n < optionsGet()->channels + 2) {
                channels[n].pulseCode = pulse_attach(dispatch, MSG_FLAG_ALLOC_PULSE, 0, receivePulse, &channels[n]);
                channels[n].clientsCode = pulse_attach(dispatch, MSG_FLAG_ALLOC_PULSE, 0, clientsPulse, &channels[n]);
                n++;
            }
            channelCoid = message_connect(dispatch, MSG_FLAG_SIDE_CHANNEL);
            stats.fc = (unsigned)(ClockCycles() >> CLOCKCYCLES_INCR_BIT) - stats.startTime;
            while (1) {
                ctp = dispatch_block(ctp);
                if (ctp == NULL) {
                    TRACE_ERROR("dev-ipc: Block error");
                    ok = 0;
                    break;
                }
                if (dispatch_handler(ctp) == -1) {
                    TRACE_ERROR("dev-ipc: Resource manager dispatch handler error");
                    break;
                }
            }
        }
    }
    return ok;
}

int channelRead(int rcvid, unsigned nbytes, channel_t *ch, int reader)
{
    int done = 0;
    ipc_msg_t *msg;

    if (ch != NULL) {
        msg = queueReadPtr(ch->rxQueue, reader);
        if (msg != NULL) {
            if (nbytes >= msg->len) {
                if (MsgReply(rcvid, msg->len, msg->data, msg->len) == -1)
                    TRACE_ERROR("dev-mlb: Can't send read reply ('%s')", strerror(errno));
                queueReadDone(ch->rxQueue, reader);
            } else {
                if (MsgError(rcvid, ENOMEM) == -1)
                    TRACE_ERROR("dev-mlb: Can't send read error ('%s')", strerror(errno));
            }
            done = 1;
        }
        flowUpdate(ch->id);
    }
    return done;
}

int receivePulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    channel_t *ch = handle;
    client_t *client;
    unsigned i;

    if (ch != NULL) {
        iofunc_notify_trigger(ch->notify, 1, IOFUNC_NOTIFY_INPUT);
        channelLock();
        for (i = 0; i < listCount(ch->clients); i++) {
            client = *(client_t **)listGet(ch->clients, i);
            if (client->rcvid != -1) {
                if (channelRead(client->rcvid, client->nbytes, ch, client->reader) == 1)
                    client->rcvid = -1;
            }
        }
        channelUnlock();
    }
    return 0;
}

client_t *clientCreate(resmgr_context_t *ctp, channel_t *ch)
{
    client_t *client = NULL;
    strbuf_t *text;

    if (ch != NULL && ctp != NULL) {
        client = calloc(1, sizeof(*client));
        if (client == NULL) {
            TRACE_ERROR("dev-ipc: Can't allocate OCB structure");
        } else {
            client->mode = MODE_NOWAIT;
            client->rcvid = -1;
            text = &client->text;
            text->data = NULL;
            text->size = 0;
            text->len = 0;
            if (ch->rxQueue != NULL) {
                if (ctp->msg->connect.ioflag & _IO_FLAG_RD)
                    client->reader = queueAddReader(ch->rxQueue);
                else
                    client->reader = -1;
            }
            channelLock();
            *(client_t **)listAdd(ch->clients) = client;
            channelUnlock();
            if (ch->id >= 2 && ch->id < 0xff && commIsOn() == 1)
                handlerWake(0);
        }
    }
    return client;
}

int ioClose(resmgr_context_t *ctp, void *reserved, client_t *client)
{
    if (client != NULL) {
        iofunc_notify_remove(ctp, client->hdr.attr->notify);
        if (client->rcvid != -1) {
            if (MsgReply(client->rcvid, 0, NULL, 0) == -1)
                TRACE_ERROR("dev-ipc: Close: Can't unblock pending client ('%s')", strerror(errno));
            client->rcvid = -1;
        }
        clientDestroy(client);
    }
    return 0;
}

int ioOpen(resmgr_context_t *ctp, io_open_t *msg, channel_t *ch, void *extra)
{
    if (ch != NULL)
        return iofunc_open_default(ctp, msg, &ch->attr, extra);
    return -1;
}

int ioRead(resmgr_context_t *ctp, io_read_t *msg, client_t *client)
{
    channel_t *ch;
    int nonblock;
    int status;
    unsigned nbytes;

    if (ctp != NULL && msg != NULL && client != NULL) {
        ch = client->hdr.attr;
        status = iofunc_read_verify(ctp, msg, &client->hdr, &nonblock);
        if (status != EOK)
            return status;
        if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
            return ENOSYS;
        if (ch->id == 0) {
            _IO_SET_READ_NBYTES(ctp, 0);
        } else if (ch->id == 1) {
            if (watchdogGetElapsed() != 0) {
                _IO_SET_READ_NBYTES(ctp, watchdogGetElapsed());
                watchdogClearElapsed();
            } else if (nonblock) {
                status = EAGAIN;
            } else {
                client->rcvid = ctp->rcvid;
                status = _RESMGR_NOREPLY;
            }
        } else if (ch->id == DEBUG_CHANNEL) {
            nbytes = statisticsPrint(client);
            nbytes = min(nbytes, msg->i.nbytes);
            _IO_SET_READ_NBYTES(ctp, nbytes);
            if (nbytes != 0) {
                SETIOV(ctp->iov, client->text.data + client->hdr.offset, nbytes);
                client->hdr.offset += nbytes;
                status = _RESMGR_NPARTS(1);
            }
        } else {
            if (!queueIsEmpty(ch->rxQueue, client->reader)) {
                if (channelRead(ctp->rcvid, msg->i.nbytes, ch, client->reader) == 1) {
                    status = _RESMGR_NOREPLY;
                } else if (nonblock) {
                    status = EAGAIN;
                } else {
                    client->rcvid = ctp->rcvid;
                    client->nbytes = msg->i.nbytes;
                    status = _RESMGR_NOREPLY;
                }
            } else if (nonblock) {
                status = EAGAIN;
            } else {
                client->rcvid = ctp->rcvid;
                client->nbytes = msg->i.nbytes;
                status = _RESMGR_NOREPLY;
            }
        }
        if (msg->i.nbytes > 0)
            ch->attr.flags |= IOFUNC_ATTR_ATIME;
    } else {
        status = ENOSYS;
    }
    return status;
}

int ioWrite(resmgr_context_t *ctp, io_write_t *msg, client_t *client)
{
    channel_t *ch;
    script_t *script;
    ipc_msg_t *out;
    char *line;
    int status;

    if (ctp != NULL && msg != NULL && client != NULL) {
        ch = client->hdr.attr;
        status = iofunc_write_verify(ctp, msg, &client->hdr, NULL);
        if (status != EOK)
            return status;
        if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
            return ENOSYS;
        if (ch->id == DEBUG_CHANNEL) {
            if (msg->i.nbytes > 0) {
                script = scriptCreate(msg->i.nbytes + 1);
                if (script != NULL) {
                    line = scriptLine(script);
                    if (resmgr_msgread(ctp, line, msg->i.nbytes, sizeof(msg->i)) != -1) {
                        line[msg->i.nbytes] = '\n';
                        scriptExecute(script, channelCommand);
                    }
                    scriptDestroy(script);
                }
                _IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
                status = EOK;
            }
        } else if (msg->i.nbytes > MAX_DATA) {
            status = EMSGSIZE;
        } else {
            out = queueWritePtr(ch->txQueue);
            if (out != NULL) {
                out->len = msg->i.nbytes;
                out->channel = ch->id;
                if (resmgr_msgread(ctp, out->data, msg->i.nbytes, sizeof(msg->i)) == -1) {
                    TRACE_ERROR("dev-ipc: Can't read client data ('%s')", strerror(errno));
                    status = ENOSYS;
                } else {
                    if (client->mode == MODE_WAIT) {
                    out->reply = REPLY_SENT;
                    out->rcvid = ctp->rcvid;
                    status = _RESMGR_NOREPLY;
                } else {
                    out->reply = REPLY_NONE;
                    out->rcvid = -1;
                    _IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
                    status = EOK;
                }
                queueWriteDone(ch->txQueue);
                    handlerWake(ch->id);
                }
            } else {
                status = ENOMEM;
            }
        }
        if (msg->i.nbytes > 0)
            ch->attr.flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
    } else {
        status = ENOSYS;
    }
    return status;
}

int ioNotify(resmgr_context_t *ctp, io_notify_t *msg, client_t *client)
{
    channel_t *ch;
    int trig;

    if (client != NULL && msg != NULL && ctp != NULL) {
        ch = client->hdr.attr;
        trig = _NOTIFY_COND_OUTPUT;
        if (msg->i.flags & _NOTIFY_COND_INPUT) {
            if (!queueIsEmpty(ch->rxQueue, client->reader))
                trig |= _NOTIFY_COND_INPUT;
        } else if (msg->i.flags & _NOTIFY_COND_OBAND) {
            channelLock();
            if (ch->clientCount != 0)
                trig |= _NOTIFY_COND_OBAND;
            channelUnlock();
        }
        return iofunc_notify(ctp, msg, ch->notify, trig, NULL, NULL);
    }
    return ENOSYS;
}

int ioUnblock(resmgr_context_t *ctp, io_pulse_t *msg, client_t *client)
{
    int status = _RESMGR_DEFAULT;

    if (client != NULL) {
        status = iofunc_unblock_default(ctp, msg, &client->hdr);
        if (status != _RESMGR_DEFAULT)
            return status;
        if (ctp != NULL && ctp->rcvid == client->rcvid) {
            client->rcvid = -1;
            status = EINTR;
        }
    }
    return status;
}
