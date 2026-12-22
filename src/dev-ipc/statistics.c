#include <stdlib.h>
#include "channel.h"
#include "options.h"
#include "stats.h"
#include "timer.h"
#include "trace.h"

extern ipc_timer_t *rateTimer __asm__("d_08052720");

unsigned cyclesToMs(unsigned cycles) __asm__("FUN_0804dc20");
unsigned cyclesToNs(unsigned cycles) __asm__("FUN_0804dce0");

int statisticsInit(unsigned startTime) __asm__("FUN_0804b720");
int statisticsInit(unsigned startTime)
{
    unsigned i;

    rateTimer = NULL;
    stats.startTime = startTime;
    stats.attachTime = 0;
    stats.loopTime = 0;
    stats.fc = 0;
    stats.irqMin = -1;
    stats.irqMax = 0;
    stats.irqTotal = 0;
    stats.rxWatchdog = 0;
    stats.txWatchdog = 0;
    stats.channels = calloc(optionsGet()->channels + 2, sizeof(channel_stats_t));
    if (stats.channels != NULL) {
        for (i = 0; i < optionsGet()->channels; i++) {
            channel_stats_t *ch = &stats.channels[i];

            ch->f0 = 0;
            ch->f4 = 0;
            ch->rxXoff = 0;
            ch->rxXon = 0;
            ch->f10 = 0;
            ch->f14 = 0;
            ch->f18 = 0;
            ch->txXoff = 0;
            ch->txXon = 0;
            ch->f24 = 0;
            ch->f28 = 0;
            ch->f2c = 0;
        }
        return 1;
    }
    return 0;
}

void statisticsStart(struct sigevent *event) __asm__("FUN_0804b7e0");
void statisticsStart(struct sigevent *event)
{
    rateTimer = timerCreate(event);
    if (rateTimer != NULL) {
        timerSet(rateTimer, 1000, 1000);
        timerStart(rateTimer);
    }
}

void statisticsStop(void) __asm__("FUN_0804b840");
void statisticsStop(void)
{
    if (rateTimer != NULL)
        timerDestroy(rateTimer);
}

void statisticsRate(void) __asm__("FUN_0804b880");
void statisticsRate(void)
{
    channel_stats_t *ch;
    unsigned rate;
    unsigned i;

    for (i = 2; i < optionsGet()->channels + 2; i++) {
        ch = &stats.channels[i];
        if (ch != NULL) {
            rate = ch->f24 - ch->f28;
            if (rate > ch->f2c)
                ch->f2c = rate;
            ch->f28 = ch->f24;
            rate = ch->f10 - ch->f14;
            if (rate > ch->f18)
                ch->f18 = rate;
            ch->f14 = ch->f10;
        }
    }
}

unsigned statisticsPrint(client_t *client) __asm__("FUN_0804b900");
unsigned statisticsPrint(client_t *client)
{
    unsigned len = 0;
    unsigned irqMin = 0;
    unsigned i;
    strbuf_t *text;
    channel_t *ch;
    channel_stats_t *st;

    if (client != NULL) {
        if (client->text.data != NULL) {
            len = client->text.len - client->hdr.offset;
        } else {
            text = &client->text;
            strbufPrintf(text, "IPC driver statistics:\n");
            strbufPrintf(text, "  Boot time: start %u / attach %u / loop %u ms\n", cyclesToMs(stats.attachTime),
                         cyclesToMs(stats.loopTime), cyclesToMs(stats.fc));
            strbufPrintf(text, "  IRQ time : min %u / max %u / total %u ns\n", stats.irqTotal != 0 ? cyclesToNs(stats.irqMin) : irqMin, cyclesToNs(stats.irqMax),
                         cyclesToNs(stats.irqTotal));
            for (i = 0; i < optionsGet()->channels + 2; i++) {
                ch = channelGet(i);
                if (ch != NULL) {
                    st = &stats.channels[i];
                    if (ch->id == 0) {
                        strbufPrintf(text, "  Flow control\n");
                        strbufPrintf(text, "    Msg cnt: rx %u / tx %u\n", st->f24, st->f10);
                    } else if (ch->id == 1) {
                        strbufPrintf(text, "  Watchdog\n");
                        strbufPrintf(text, "    Count  : rx %u / tx %u\n", stats.rxWatchdog, stats.txWatchdog);
                        strbufPrintf(text, "    Msg cnt: rx %u / tx %u\n", st->f24, st->f10);
                    } else {
                        strbufPrintf(text, "  Channel %u\n", i);
                        queueLock(ch->rxQueue);
                        queueLock(ch->txQueue);
                        strbufPrintf(text, "    Msgs (cnt|size|queue|rate): rx %u|%u|%u|%u / tx %u|%u|%u|%u\n",
                                     st->f24, st->f4, queueFree(ch->rxQueue), st->f2c, st->f10, st->f0,
                                     queueFree(ch->txQueue), st->f18);
                        strbufPrintf(text, "    FlowCtrl (state|XOFF|XON) : rx %s|%u|%u / tx %s|%u|%u\n",
                                     ch->rxOn == 1 ? "XON" : "XOFF", st->txXoff, st->txXon,
                                     ch->txOn == 1 ? "XON" : "XOFF", st->rxXoff, st->rxXon);
                        queueUnlock(ch->txQueue);
                        queueUnlock(ch->rxQueue);
                    }
                }
            }
            strbufPrintf(text, "Statistics end\n");
            len = client->text.len;
        }
    }
    return len;
}

void statisticsTrace(void) __asm__("FUN_0804bb80");
void statisticsTrace(void)
{
    channel_stats_t *st;
    unsigned irqMin = 0;
    unsigned i;

    TRACE_INFO("dev-ipc: Driver statistics:");
    TRACE_INFO("dev-ipc:   Boot time: start %u / attach %u / loop %u ms", cyclesToMs(stats.attachTime),
               cyclesToMs(stats.loopTime), cyclesToMs(stats.fc));
    TRACE_INFO("dev-ipc:   IRQ time : min %u / max %u / total %u ns",
               stats.irqTotal != 0 ? cyclesToNs(stats.irqMin) : irqMin, cyclesToNs(stats.irqMax),
               cyclesToNs(stats.irqTotal));
    for (i = 0; i < optionsGet()->channels + 2; i++) {
        st = &stats.channels[i];
        if (i == 0) {
            TRACE_INFO("dev-ipc:   Flow control");
            TRACE_INFO("dev-ipc:     Msg cnt: rx %u / tx %u", st->f24, st->f10);
        } else if (i == 1) {
            TRACE_INFO("dev-ipc:   Watchdog");
            TRACE_INFO("dev-ipc:     Count  : rx %u / tx %u", stats.rxWatchdog, stats.txWatchdog);
            TRACE_INFO("dev-ipc:     Msg cnt: rx %u / tx %u", st->f24, st->f10);
        } else {
            TRACE_INFO("dev-ipc:   Channel %u", i);
            TRACE_INFO("dev-ipc:     Msgs (cnt|size|rate): rx %u|%u|%u / tx %u|%u|%u", st->f24, st->f4, st->f2c,
                       st->f10, st->f0, st->f18);
            TRACE_INFO("dev-ipc:     FlowCtrl (XOFF|XON) : rx %u|%u / tx %u|%u", st->txXoff, st->txXon, st->rxXoff,
                       st->rxXon);
        }
    }
    TRACE_INFO("dev-ipc: Statistics end");
}
