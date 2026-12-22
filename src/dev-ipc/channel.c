#include <stdlib.h>
#include <devctl.h>
#include <sys/neutrino.h>
#include <unistd.h>
#include "channel.h"
#include "mutex.h"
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

extern unsigned char commActive __asm__("d_08052110");
extern pthread_mutex_t *channelMutex __asm__("d_08052118");

void flowStart(void) __asm__("FUN_080424e0");
void flowStop(void) __asm__("FUN_08042520");
void handlerStart(void) __asm__("FUN_08046f60");
void handlerStop(void) __asm__("FUN_08046fa0");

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

int channelCreate(void)
{
    options_t *options = optionsGet();
    int created = 0;
    unsigned i;

    sprintf(debugChannel.name, "/dev/%s/debug", options->name);
    iofunc_attr_init(&debugChannel.attr, S_IFNAM | 0444, NULL, NULL);
    debugChannel.attr.mount = &channelMount;
    IOFUNC_NOTIFY_INIT(debugChannel.notify);
    debugChannel.rxQueue = NULL;
    debugChannel.txQueue = NULL;
    debugChannel.id = DEBUG_CHANNEL;
    debugChannel.clientCount = 0;
    debugChannel.clients = listCreate(4, 10);
    channels = calloc(options->channels + 2, sizeof(channel_t));
    if (channels != NULL) {
        for (i = 0; i < options->channels + 2; i++) {
            if (i == 0) {
                sprintf(channels[i].name, "/dev/%s/onoff", options->name);
                iofunc_attr_init(&channels[i].attr, S_IFNAM | 0444, NULL, NULL);
                channels[i].priority = 0;
                channels[i].rxQueue = NULL;
                channels[i].txQueue = NULL;
            } else if (i == 1) {
                sprintf(channels[i].name, "/dev/%s/watchdog", options->name);
                iofunc_attr_init(&channels[i].attr, S_IFNAM | 0444, NULL, NULL);
                channels[i].priority = 0xff;
                channels[i].rxQueue = NULL;
                channels[i].txQueue = queueCreate(READERS, sizeof(ipc_msg_t), 1);
            } else {
                sprintf(channels[i].name, "/dev/%s/ch%d", options->name, i);
                iofunc_attr_init(&channels[i].attr, S_IFNAM | 0666, NULL, NULL);
                channels[i].priority = 100;
                channels[i].rxQueue = queueCreate(READERS, 0x100, MESSAGES);
                channels[i].txQueue = queueCreate(READERS, sizeof(ipc_msg_t), MESSAGES);
            }
            channels[i].id = i;
            channels[i].attr.mount = &channelMount;
            channels[i].clientCount = 0;
            channels[i].clients = listCreate(4, 10);
            channels[i].txReader = queueAddReader(channels[i].txQueue);
            IOFUNC_NOTIFY_INIT(channels[i].notify);
        }
        channelMutex = mutexCreate();
        if (channelMutex != NULL)
            created = 1;
    }
    return created;
}

void channelDestroy(void)
{
    unsigned i;

    if (debugChannel.resmgrId != -1) {
        if (resmgr_detach(dispatch, debugChannel.resmgrId, 0) == -1)
            TRACE_ERROR("dev-ipc: Can't detach device '%s'", debugChannel.name);
    }
    for (i = 0; i < optionsGet()->channels + 2; i++) {
        if (channels[i].resmgrId != -1) {
            if (resmgr_detach(dispatch, channels[i].resmgrId, 0) == -1)
                TRACE_ERROR("dev-ipc: Can't detach device '%s'", channels[i].name);
        }
        if (channels != NULL) {
            listDestroy(channels[i].clients);
            queueDestroy(channels[i].rxQueue);
            queueDestroy(channels[i].txQueue);
        }
    }
    if (channels != NULL) {
        free(channels);
        channels = NULL;
    }
    mutexDestroy(channelMutex);
}

void commOn(void)
{
    handlerStart();
    flowStart();
    watchdogStart();
    commActive = 1;
    TRACE_DEBUG1("dev-ipc: Communication switched on");
}

int commIsOn(void)
{
    return commActive;
}

void channelLock(void)
{
    mutexLock(channelMutex);
}

void channelUnlock(void)
{
    mutexUnlock(channelMutex);
}

channel_t *channelGet(unsigned id)
{
    if (channels == NULL || id >= optionsGet()->channels + 2)
        return NULL;
    return &channels[id];
}

void channelCommand(const char *name, const char *args, void *data)
{
    channel_t *ch;
    unsigned level;

    if (name != NULL && args != NULL) {
        if (strcmp("enableTrace", name) == 0) {
            ch = channelGet(scriptNumber(args));
            if (ch != NULL) {
                ch->trace = 1;
                TRACE_INFO("dev-ipc: Trace enabled (ch: %u)", ch->id);
            }
        } else if (strcmp("disableTrace", name) == 0) {
            ch = channelGet(scriptNumber(args));
            if (ch != NULL) {
                ch->trace = 0;
                TRACE_INFO("dev-ipc: Trace disabled (ch: %u)", ch->id);
            }
        } else if (strcmp("traceChannel", name) == 0) {
            if (scriptNumber(args) == 1) {
                traceSetPrint(trace, 1);
                TRACE_INFO("dev-ipc: Trace channel set to PRINTF");
            } else {
                traceSetPrint(trace, 0);
                TRACE_INFO("dev-ipc: Trace channel set to SLOG");
            }
        } else if (strcmp("verbose", name) == 0) {
            level = scriptNumber(args);
            traceSetLevel(trace, level);
            TRACE_INFO("dev-ipc: Trace level set to %u", level);
        } else {
            TRACE_ERROR("dev-ipc: Unknown command '%s'", name);
        }
    }
}

int channelNotify(channel_t *ch)
{
    if (ch != NULL)
        return MsgSendPulse(channelCoid, -1, ch->pulseCode, 0);
    return -1;
}

void channelSetClients(channel_t *ch, unsigned char count)
{
    if (commActive == 1 && ch != NULL) {
        channelLock();
        if (ch->clientCount != count) {
            TRACE_DEBUG1("dev-ipc: Client count changed (ch:%u, old:%u, new:%u)", ch->id, ch->clientCount, count);
            ch->clientCount = count;
            if (MsgSendPulse(channelCoid, -1, ch->clientsCode, 0) == -1)
                TRACE_ERROR("dev-ipc: Can't send receive pulse ('%s')", strerror(errno));
        }
        channelUnlock();
    }
}

void commOff(void)
{
    unsigned i;

    handlerStop();
    flowStop();
    watchdogStop();
    for (i = 0; i < optionsGet()->channels + 2; i++)
        channelSetClients(&channels[i], 0);
    commActive = 0;
    TRACE_DEBUG1("dev-ipc: Communication switched off");
}

void channelReply(int reply, int rcvid, int status)
{
    if (reply == REPLY_SENT) {
        if (status >= 0) {
            if (MsgReply(rcvid, status, NULL, 0) == -1)
                TRACE_ERROR("dev-ipc: Can't report transmission status ('%s')", strerror(errno));
        } else {
            if (MsgError(rcvid, ETIME) == -1)
                TRACE_ERROR("dev-ipc: Can't report transmission error ('%s')", strerror(errno));
        }
    }
}

int channelFlagWatchdog(unsigned char which)
{
    return MsgSendPulse(channelCoid, -1, channels[1].pulseCode, 0);
}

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

void clientDestroy(client_t *client)
{
    channel_t *ch;
    unsigned i;

    if (client != NULL) {
        ch = client->hdr.attr;
        channelLock();
        for (i = 0; i < listCount(ch->clients); i++) {
            if (*(client_t **)listGet(ch->clients, i) == client) {
                listRemove(ch->clients, i);
                break;
            }
        }
        channelUnlock();
        if (ch->rxQueue != NULL) {
            queueRemoveReader(ch->rxQueue, client->reader);
            flowUpdate(ch->id);
        }
        if (ch->id >= 2 && ch->id < 0xff && commIsOn() == 1)
            handlerWake(0);
        if (client->text.data != NULL)
            free(client->text.data);
        free(client);
    }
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

int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, client_t *client)
{
    channel_t *ch;
    unsigned char *data;
    int status;
    int nbytes;

    if (client != NULL && msg != NULL && ctp != NULL) {
        ch = client->hdr.attr;
        status = iofunc_devctl_default(ctp, msg, &client->hdr);
        if (status != _RESMGR_DEFAULT)
            return status;
        nbytes = 0;
        status = EOK;
        data = _DEVCTL_DATA(msg->i);
        if (ch->id == 0) {
            switch ((unsigned)msg->i.dcmd) {
            case DCMD_IPC_ON:
                if (!commIsOn()) {
                    commOn();
                    handlerWake(0);
                }
                break;
            case DCMD_IPC_OFF:
                commOff();
                handlerWake(0);
                break;
            default:
                return ENOSYS;
            }
        } else if (ch->id == 1) {
        } else if (ch->id == DEBUG_CHANNEL) {
        } else {
            switch ((unsigned)msg->i.dcmd) {
            case DCMD_IPC_GETPRIORITY:
                *data = ch->priority;
                nbytes = 1;
                break;
            case DCMD_IPC_SETPRIORITY:
                channelLock();
                ch->priority = *data;
                channelUnlock();
                handlerSort();
                break;
            case DCMD_IPC_CLIENTS:
                channelLock();
                *(unsigned *)data = ch->clientCount;
                channelUnlock();
                nbytes = 4;
                break;
            case DCMD_IPC_MAXSIZE:
                *(unsigned *)data = MAX_DATA;
                nbytes = 4;
                break;
            case DCMD_IPC_SETMODE:
                if (*data == MODE_NOWAIT || *data == MODE_WAIT)
                    client->mode = *data;
                else
                    return ENOSYS;
                break;
            default:
                return ENOSYS;
            }
        }
        memset(&msg->o, 0, sizeof(msg->o));
        msg->o.ret_val = status;
        msg->o.nbytes = nbytes;
        return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + nbytes);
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
