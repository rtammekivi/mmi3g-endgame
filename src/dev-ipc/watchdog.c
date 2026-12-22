#include "channel.h"
#include "stats.h"
#include "timer.h"
#include "trace.h"
#include "watchdog.h"

extern unsigned char elapsed __asm__("d_08052728");
extern unsigned char active __asm__("d_08052729");
extern ipc_timer_t *rxTimer __asm__("d_0805272c");
extern ipc_timer_t *txTimer __asm__("d_08052730");

int watchdogCreate(struct sigevent *rxEvent, struct sigevent *txEvent)
{
    int created = 0;

    elapsed = 0;
    active = 0;
    rxTimer = timerCreate(rxEvent);
    if (rxTimer != NULL) {
        timerSet(rxTimer, 1000, 1000);
        created = 1;
    }
    txTimer = timerCreate(txEvent);
    if (txTimer != NULL) {
        timerSet(txTimer, 500, 500);
        created = 1;
    }
    return created;
}

void watchdogDestroy(void)
{
    timerDestroy(rxTimer);
    timerDestroy(txTimer);
}

void watchdogElapsed(unsigned char which)
{
    if (active == 1) {
        elapsed |= which;
        channelFlagWatchdog(which);
        if (which == WATCHDOG_RX) {
            TRACE_ERROR("dev-ipc: RX watchdog elapsed");
            stats.rxWatchdog++;
        } else {
            TRACE_ERROR("dev-ipc: TX watchdog elapsed");
            stats.txWatchdog++;
        }
    }
}

unsigned char watchdogGetElapsed(void)
{
    return elapsed;
}

void watchdogClearElapsed(void)
{
    elapsed = 0;
}

void watchdogStart(void)
{
    active = 1;
    if (timerStart(rxTimer) == -1)
        TRACE_ERROR("dev-ipc: Can't start watchdog rx timer");
    if (timerStart(txTimer) == -1)
        TRACE_ERROR("dev-ipc: Can't start watchdog tx timer");
}

void watchdogStop(void)
{
    active = 0;
    if (timerStop(rxTimer) == -1)
        TRACE_ERROR("dev-ipc: Can't stop watchdog rx timer");
    if (timerStop(txTimer) == -1)
        TRACE_ERROR("dev-ipc: Can't stop watchdog tx timer");
}

void watchdogRestart(unsigned char which)
{
    switch (which) {
    case WATCHDOG_RX:
        if (timerStart(rxTimer) == -1)
            TRACE_ERROR("dev-ipc: Can't restart watchdog rx timer");
        break;
    case WATCHDOG_TX:
        if (timerStart(txTimer) == -1)
            TRACE_ERROR("dev-ipc: Can't restart watchdog tx timer");
        break;
    }
}

void watchdogSend(void)
{
    channel_t *ch = channelGet(1);
    ipc_msg_t *msg;

    if (ch != NULL && active == 1) {
        msg = queueWritePtr(ch->txQueue);
        if (msg != NULL) {
            msg->reply = REPLY_NONE;
            msg->len = 0;
            msg->channel = 1;
            queueWriteDone(ch->txQueue);
            handlerWake(1);
        }
    }
}
