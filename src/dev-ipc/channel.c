#include <stdlib.h>
#include <sys/neutrino.h>
#include "channel.h"
#include "mutex.h"
#include "options.h"
#include "script.h"
#include "trace.h"
#include "watchdog.h"

extern unsigned char commActive __asm__("d_08052110");
extern pthread_mutex_t *lock __asm__("d_08052118");

void flowStart(void) __asm__("FUN_080424e0");
void flowStop(void) __asm__("FUN_08042520");
void handlerStart(void) __asm__("FUN_08046f60");
void handlerStop(void) __asm__("FUN_08046fa0");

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
        lock = mutexCreate();
        if (lock != NULL)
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
    mutexDestroy(lock);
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
    mutexLock(lock);
}

void channelUnlock(void)
{
    mutexUnlock(lock);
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
