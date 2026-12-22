#include <stdlib.h>
#include <unistd.h>
#include <atomic.h>
#include "trace.h"
#include "options.h"
#include "stats.h"
#include "mutex.h"
#include "hal.h"
#include "timer.h"
#include "watchdog.h"
#include "channel.h"
#include "handler.h"

#define FLAG_FLOW 1
#define PROTOCOL_2 0x20
#define TOGGLE 0x80
#define CHANNEL_MASK 0x3f

typedef struct entry {
    channel_t *channel;
    struct entry *next;
} entry_t;

typedef struct level {
    entry_t *current;
    entry_t *first;
    struct level *next;
} level_t;

extern unsigned char rxToggle __asm__("d_08051d50");
extern int chid __asm__("d_08051d54");
extern int coid __asm__("d_08051d58");
extern unsigned char idle __asm__("d_080520c4");
extern int pending __asm__("d_080520c8");
extern pthread_mutex_t *pendingMutex __asm__("d_080520cc");
extern event_t *sendEvent __asm__("d_080520d0");
extern thread_t *handler __asm__("d_080520d4");
extern volatile unsigned flags __asm__("d_080520d8");
extern channel_t *txChannel __asm__("d_080520dc");
extern unsigned char txToggle __asm__("d_080520e0");
extern unsigned retries __asm__("d_080520e4");
extern pthread_mutex_t *sortMutex __asm__("d_080520e8");
extern event_t *rateEvent __asm__("d_080520ec");
extern event_t *timeoutEvent __asm__("d_080520f0");
extern event_t *errorEvent __asm__("d_080520f4");
extern event_t *nackEvent __asm__("d_080520f8");
extern event_t *ackEvent __asm__("d_080520fc");
extern event_t *txWatchdogEvent __asm__("d_08052100");
extern event_t *rxWatchdogEvent __asm__("d_08052104");
extern event_t *rxEvent __asm__("d_08052108");
extern level_t *levels __asm__("d_0805210c");

void flowInit(void) __asm__("FUN_08042440");
unsigned char flowTxOn(channel_t *ch) __asm__("FUN_080425a0");
void flowUpdate(unsigned char id) __asm__("FUN_080425e0");
void flowReceive(unsigned char version, unsigned char count) __asm__("FUN_08042700");
void flowSend(unsigned char type) __asm__("FUN_08042ac0");
void statisticsStart(struct sigevent *event) __asm__("FUN_0804b7e0");
void statisticsStop(void) __asm__("FUN_0804b840");
void statisticsRate(void) __asm__("FUN_0804b880");

int handlerRepeat(ipc_timer_t *timer) __asm__("FUN_08044ea0");
void handlerDone(thread_t *thread, ipc_timer_t *timer, unsigned char failed) __asm__("FUN_08045140");
void handlerRun(thread_t *thread, void *arg) __asm__("FUN_08045440");
void levelsFree(void) __asm__("FUN_08046600");

int handlerRepeat(ipc_timer_t *timer)
{
    ipc_msg_t *msg;

    if (optionsGet()->protocol == PROTOCOL_2 && retries <= 3) {
        retries++;
        if (txChannel->id == 0) {
            TRACE_WARNING("dev-ipc: Repeat flow ctrl message");
            halStartWrite(retries);
            flowSend(txToggle);
            halEndWrite();
        } else {
            msg = queueReadPtr(txChannel->txQueue, txChannel->txReader);
            if (msg != NULL) {
                TRACE_WARNING("dev-ipc: Repeat message (ch: %u)", msg->channel & CHANNEL_MASK);
                halStartWrite(retries);
                halWrite(msg->len + 2, msg);
                halEndWrite();
            }
        }
        if (timerStart(timer) == -1)
            TRACE_ERROR("dev-ipc: Can't start ack timer");
        return 1;
    }
    return 0;
}

void handlerDone(thread_t *thread, ipc_timer_t *timer, unsigned char failed)
{
    ipc_msg_t *msg;

    if (txChannel->id != 0) {
        msg = queueReadPtr(txChannel->txQueue, txChannel->txReader);
        if (msg != NULL) {
            msg->channel &= CHANNEL_MASK;
            stats.channels[msg->channel].f10++;
            if (txChannel->trace == 1)
                TRACE_DEBUG2("dev-ipc: Msg [TX, ch: %02u, len: %03u]: %s", msg->channel, msg->len,
                             dumpHex(msg->data, msg->len, txChannel->dump, sizeof(txChannel->dump)));
            if (failed == 1)
                channelReply(msg->reply, msg->rcvid, -1);
            else
                channelReply(msg->reply, msg->rcvid, msg->len);
            queueReadDone(txChannel->txQueue, txChannel->txReader);
            mutexLock(pendingMutex);
            pending--;
            mutexUnlock(pendingMutex);
        }
    } else {
        stats.channels[0].f10++;
    }
    if (failed == 1) {
        watchdogElapsed(WATCHDOG_TX);
    } else {
        if (timerStop(timer) == -1)
            TRACE_ERROR("dev-ipc: Can't stop ack timer");
        watchdogRestart(WATCHDOG_TX);
    }
    if (optionsGet()->protocol == PROTOCOL_2)
        txToggle = txToggle == 0 ? TOGGLE : 0;
    txChannel = NULL;
    retries = 0;
    if (pending != 0 || (flags & FLAG_FLOW))
        pulseSend(thread, sendEvent, 0);
}

void handlerRun(thread_t *thread, void *arg)
{
    struct _pulse pulse;
    unsigned char head[4];
    struct timespec start;
    struct timespec now;
    ipc_timer_t *timer;
    channel_t *ch;
    channel_t *one;
    ipc_msg_t *msg;
    channel_t *tx;
    ipc_msg_t *out;
    level_t *level;
    entry_t *entry;
    int count;
    int tries;
    int sent;
    int again;
    int ret;

    TRACE_INFO("dev-ipc: Handler thread started");
    timer = timerCreate(&timeoutEvent->sig);
    if (timer == NULL) {
        TRACE_ERROR("dev-ipc: Error in creating ACK timer");
        return;
    }
    if (optionsGet()->protocol == PROTOCOL_2)
        timerSet(timer, 100, 0);
    else
        timerSet(timer, 500, 0);
    threadAddEvent(thread, coid, 30);
    threadSetState(thread, THREAD_RUNNING);
    halSetRxEvent(&rxEvent->sig, thread);
    halClearRxInterrupt();
    halEnableRxInterrupt();
    halSetAckEvent(&ackEvent->sig, thread);
    halClearAckInterrupt();
    halEnableAckInterrupt();
    halSetNackEvent(&nackEvent->sig, thread);
    halSetErrorEvent(&errorEvent->sig, thread);
    halClearErrorInterrupt();
    halEnableErrorInterrupt();
    while (1) {
        ret = pulseReceive(thread, chid, &pulse, 0);
        if (ret == EOK) {
            if (pulse.code == sendEvent->sig.sigev_code) {
                if (txChannel == NULL) {
                    if (flags & FLAG_FLOW) {
                        atomic_clr(&flags, FLAG_FLOW);
                        halStartWrite(retries);
                        flowSend(txToggle);
                        halEndWrite();
                        if (timerStart(timer) == -1)
                            TRACE_ERROR("dev-ipc: Can't start ack timer");
                        txChannel = channelGet(0);
                    } else {
                        sent = 0;
                        mutexLock(pendingMutex);
                        idle = 0;
                        count = pending;
                        mutexUnlock(pendingMutex);
                        mutexLock(sortMutex);
                        for (level = levels; level != NULL && !sent; level = level->next) {
                            entry = level->current;
                            do {
                                tx = entry->channel;
                                if (flowTxOn(tx) == 1) {
                                    out = queueReadPtr(tx->txQueue, tx->txReader);
                                    if (out != NULL) {
                                        out->channel |= txToggle;
                                        halStartWrite(retries);
                                        halWrite(out->len + 2, out);
                                        halEndWrite();
                                        if (timerStart(timer) == -1)
                                            TRACE_ERROR("dev-ipc: Can't start ack timer");
                                        if (out->len > stats.channels[out->channel].f0)
                                            stats.channels[out->channel].f0 = out->len;
                                        sent = 1;
                                        txChannel = tx;
                                        level->current = entry->next;
                                        break;
                                    }
                                }
                                entry = entry->next;
                            } while (level->current != entry);
                        }
                        mutexUnlock(sortMutex);
                        if (!sent) {
                            again = 0;
                            mutexLock(pendingMutex);
                            if (count != pending)
                                again = 1;
                            else
                                idle = 1;
                            mutexUnlock(pendingMutex);
                            if (again == 1 || (flags & FLAG_FLOW))
                                pulseSend(thread, sendEvent, 0);
                        }
                    }
                }
            } else if (pulse.code == ackEvent->sig.sigev_code) {
                if (txChannel != NULL)
                    handlerDone(thread, timer, 0);
            } else if (pulse.code == timeoutEvent->sig.sigev_code) {
                if (txChannel != NULL) {
                    TRACE_WARNING("dev-ipc: ACK timeout");
                    if (handlerRepeat(timer) == 0)
                        handlerDone(thread, timer, 1);
                }
            } else if (pulse.code == nackEvent->sig.sigev_code) {
                if (txChannel != NULL) {
                    TRACE_WARNING("dev-ipc: NACK received");
                    if (handlerRepeat(timer) == 0)
                        handlerDone(thread, timer, 1);
                }
            } else if (pulse.code == errorEvent->sig.sigev_code) {
                TRACE_WARNING("dev-ipc: Receive error detected (%u)", errorEvent->sig.sigev_value.sival_int);
                halResetError();
            } else if (pulse.code == txWatchdogEvent->sig.sigev_code) {
                watchdogSend();
            } else if (pulse.code == rxEvent->sig.sigev_code) {
                halStartRead();
                halRead(sizeof(head), head);
                if (optionsGet()->protocol != PROTOCOL_2)
                    rxToggle = 0xff;
                switch (head[1] & CHANNEL_MASK) {
                case 0:
                    flowReceive(head[2], head[3]);
                    if (pending != 0 || (flags & FLAG_FLOW))
                        pulseSend(thread, sendEvent, 0);
                    stats.channels[0].f24++;
                    watchdogRestart(WATCHDOG_RX);
                    break;
                case 1:
                    one = channelGet(1);
                    stats.channels[1].f24++;
                    if (one != NULL && one->trace == 1)
                        TRACE_DEBUG2("dev-ipc: Msg [RX, ch: %02u, len: %03u]:", 1, 0);
                    watchdogRestart(WATCHDOG_RX);
                    break;
                default:
                    if (rxToggle != (head[1] & TOGGLE)) {
                        ch = channelGet(head[1] & CHANNEL_MASK);
                        if (ch != NULL) {
                            tries = 0;
                            clock_gettime(CLOCK_REALTIME, &start);
                            while (1) {
                                if (head[0] == 0xff)
                                    head[0] = 0xfe;
                                tries++;
                                msg = queueWritePtr(ch->rxQueue);
                                if (msg != NULL) {
                                    msg->len = head[0];
                                    msg->channel = head[1] & CHANNEL_MASK;
                                    msg->data[0] = head[2];
                                    msg->data[1] = head[3];
                                    if (msg->len > 2)
                                        halRead(msg->len - 2, &msg->data[2]);
                                    stats.channels[msg->channel].f24++;
                                    if (msg->len > stats.channels[msg->channel].f4)
                                        stats.channels[msg->channel].f4 = msg->len;
                                    if (ch->trace == 1)
                                        TRACE_DEBUG2("dev-ipc: Msg [RX, ch: %02u, len: %03u]: %s", msg->channel,
                                                     msg->len, dumpHex(msg->data, msg->len, ch->dump, sizeof(ch->dump)));
                                    tries = 0;
                                    queueWriteDone(ch->rxQueue);
                                    channelNotify(ch);
                                    watchdogRestart(WATCHDOG_RX);
                                }
                                flowUpdate(head[1] & CHANNEL_MASK);
                                if (tries == 0)
                                    break;
                                if (tries == 1) {
                                    clock_gettime(CLOCK_REALTIME, &start);
                                } else {
                                    clock_gettime(CLOCK_REALTIME, &now);
                                    if ((now.tv_sec - start.tv_sec) * 1000 +
                                            (now.tv_nsec - start.tv_nsec) / 1000000 > 299U) {
                                        watchdogElapsed(WATCHDOG_RX);
                                        break;
                                    }
                                }
                                if (usleep(500) == -1)
                                    TRACE_ERROR("dev-ipc: Error in waiting for additional read access ('%s')",
                                                strerror(errno));
                            }
                        } else {
                            TRACE_ERROR("dev-ipc: Message for unknown channel received");
                        }
                    } else {
                        TRACE_WARNING("dev-ipc: Repeated message detected (ch: %u)", head[1] & CHANNEL_MASK);
                        watchdogRestart(WATCHDOG_RX);
                    }
                }
                rxToggle = head[1] & TOGGLE;
                halEndRead();
            } else if (pulse.code == rxWatchdogEvent->sig.sigev_code) {
                watchdogElapsed(WATCHDOG_RX);
            } else if (pulse.code == rateEvent->sig.sigev_code) {
                statisticsRate();
            }
        } else {
            if (ret != EINTR)
                TRACE_ERROR("dev-ipc: Error waiting for pulse");
            break;
        }
    }
    timerDestroy(timer);
    halClearRxInterrupt();
    halDisableRxInterrupt();
    halClearRxEvent();
    halClearAckInterrupt();
    halDisableAckInterrupt();
    halClearAckEvent();
    TRACE_INFO("dev-ipc: Handler thread terminated");
}

void levelsFree(void)
{
    level_t *level = levels;
    level_t *last;
    entry_t *entry;
    entry_t *current;

    while (level != NULL) {
        last = level;
        entry = level->current;
        do {
            current = entry;
            entry = entry->next;
            free(current);
        } while (level->first != entry);
        level = level->next;
        free(last);
    }
}

void handlerSort(void)
{
    options_t *opt = optionsGet();
    channel_t **list;
    channel_t *ch;
    level_t *level;
    level_t *next;
    level_t *lev;
    entry_t *ent;
    entry_t *entry = NULL;
    unsigned char priority;
    unsigned count;
    unsigned max;
    unsigned i;
    unsigned j;
    unsigned short n;

    mutexLock(sortMutex);
    list = calloc(opt->channels + 2, sizeof(*list));
    if (list != NULL) {
        priority = 0;
        level = NULL;
        count = 0;
        if (levels != NULL) {
            levelsFree();
            levels = NULL;
        }
        for (i = 1; i < opt->channels + 2; i++) {
            ch = channelGet(i);
            if (ch != NULL) {
                list[count] = ch;
                count++;
            }
        }
        if (count > 1) {
            for (i = 0; i < count - 1; i++) {
                max = i;
                for (j = i + 1; j < count; j++) {
                    if (list[j]->priority < list[max]->priority)
                        max = j;
                }
                ch = list[max];
                list[max] = list[i];
                list[i] = ch;
            }
        }
        for (i = 0; i < count; i++) {
            entry = calloc(1, sizeof(*entry));
            if (entry != NULL) {
                entry->channel = list[i];
                entry->next = NULL;
                if (level == NULL || list[i]->priority != priority) {
                    next = calloc(1, sizeof(*next));
                    if (next != NULL) {
                        priority = list[i]->priority;
                        if (level == NULL) {
                            levels = next;
                        } else {
                            level->next = next;
                            level->current->next = level->first;
                            level->current = level->first;
                        }
                        next->current = entry;
                        next->first = entry;
                        next->next = NULL;
                        level = next;
                    } else {
                        TRACE_ERROR("Can't allocate priority level");
                    }
                } else {
                    level->current->next = entry;
                    level->current = entry;
                }
            } else {
                TRACE_ERROR("dev-ipc: Can't allocate priority list entry");
            }
        }
        if (level != NULL) {
            level->current->next = level->first;
            level->current = level->first;
        }
        free(list);
    }
    if (traceGetLevel(trace) > 6) {
        lev = levels;
        n = 0;
        TRACE_DEBUG2("dev-ipc: Priority list");
        while (lev != NULL) {
            ent = lev->current;
            do {
                TRACE_DEBUG2("dev-ipc:   Level (%u) -> Entry (%u, %u)", n, ent->channel->id, ent->next->channel->id);
                ent = ent->next;
            } while (lev->current != ent);
            n++;
            lev = lev->next;
        }
    }
    mutexUnlock(sortMutex);
}

int handlerInit(void)
{
    int ok = 1;
    options_t *opt = optionsGet();

    flags = 0;
    sortMutex = mutexCreate();
    if (sortMutex == NULL) {
        TRACE_ERROR("dev-ipc: Can't create sort mutex");
        ok = 0;
    }
    pendingMutex = mutexCreate();
    if (pendingMutex == NULL) {
        TRACE_ERROR("dev-ipc: Can't create transmit mutex");
        ok = 0;
    }
    chid = channelOpen(1);
    coid = channelConnect(chid);
    rxEvent = eventCreate(coid, opt->priority);
    rxWatchdogEvent = eventCreate(coid, opt->priority);
    sendEvent = eventCreate(coid, opt->priority);
    txWatchdogEvent = eventCreate(coid, opt->priority);
    ackEvent = eventCreate(coid, opt->priority);
    nackEvent = eventCreate(coid, opt->priority);
    errorEvent = eventCreate(coid, opt->priority);
    timeoutEvent = eventCreate(coid, opt->priority);
    rateEvent = eventCreate(coid, opt->priority);
    watchdogCreate(&rxWatchdogEvent->sig, &txWatchdogEvent->sig);
    flowInit();
    handlerSort();
    statisticsStart(&rateEvent->sig);
    if (halAttachInterrupt() == -1) {
        TRACE_ERROR("dev-ipc: Can't attach interrupts");
    } else if (ok == 1) {
        handler = threadCreate();
        if (handler != NULL)
            threadStart(handler, handlerRun, opt->priority, NULL);
    }
    return 1;
}

void handlerExit(void)
{
    threadDestroy(handler, 1000);
    levelsFree();
    watchdogDestroy();
    statisticsStop();
    eventDestroy(rxEvent);
    eventDestroy(sendEvent);
    eventDestroy(rxWatchdogEvent);
    eventDestroy(txWatchdogEvent);
    eventDestroy(ackEvent);
    eventDestroy(nackEvent);
    eventDestroy(errorEvent);
    eventDestroy(timeoutEvent);
    eventDestroy(rateEvent);
    channelDisconnect(coid);
    channelClose(chid);
    mutexDestroy(sortMutex);
    mutexDestroy(pendingMutex);
    halDetachInterrupt();
}

void handlerStart(void)
{
    retries = 0;
    rxToggle = 0xff;
    txToggle = 0;
    txChannel = NULL;
}

void handlerStop(void)
{
}

void handlerWake(unsigned char data)
{
    int wake;

    if (data == 0) {
        if ((flags & FLAG_FLOW) == 0) {
            atomic_set(&flags, FLAG_FLOW);
            wake = 1;
        } else {
            wake = 0;
        }
    } else {
        wake = 0;
        mutexLock(pendingMutex);
        if (pending == 0 || idle == 1) {
            wake = 1;
            idle = 0;
        }
        pending++;
        mutexUnlock(pendingMutex);
    }
    if (wake == 1)
        pulseSend(handler, sendEvent, 0);
}

