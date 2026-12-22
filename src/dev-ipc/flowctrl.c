#include "trace.h"
#include "options.h"
#include "stats.h"
#include "hal.h"
#include "channel.h"

extern unsigned char flowActive __asm__("d_08051f74");

typedef struct flow_msg {
    unsigned char channel;
    unsigned char clients;
    unsigned char state;
    unsigned char count;
} flow_msg_t;

void flowInit(void) __asm__("FUN_08042440");
void flowInit(void)
{
    channel_t *ch;
    unsigned i;

    flowActive = 0;
    channelLock();
    for (i = 0; i < optionsGet()->channels + 2; i++) {
        ch = channelGet(i);
        if (ch != NULL) {
            if (i == 0)
                ch->rxOn = 0;
            else
                ch->rxOn = 1;
            ch->txOn = 0;
        }
    }
    channelUnlock();
}

void flowStart(void) __asm__("FUN_080424e0");
void flowStart(void)
{
    channel_t *ch;

    channelLock();
    ch = channelGet(0);
    if (ch != NULL)
        ch->rxOn = 1;
    channelUnlock();
    flowActive = 1;
}

void flowStop(void) __asm__("FUN_08042520");
void flowStop(void)
{
    channel_t *ch;
    unsigned i;

    flowActive = 0;
    channelLock();
    for (i = 0; i < optionsGet()->channels + 2; i++) {
        ch = channelGet(i);
        if (ch != NULL) {
            if (i == 0)
                ch->rxOn = 0;
            ch->txOn = 0;
        }
    }
    channelUnlock();
}

unsigned char flowTxOn(channel_t *ch) __asm__("FUN_080425a0");
unsigned char flowTxOn(channel_t *ch)
{
    unsigned char on = 0;

    if (ch != NULL) {
        channelLock();
        on = ch->txOn;
        channelUnlock();
    }
    return on;
}

void flowUpdate(unsigned char id) __asm__("FUN_080425e0");
void flowUpdate(unsigned char id)
{
    channel_t *ch;
    int changed;

    if (flowActive == 1 && id > 1) {
        ch = channelGet(id);
        if (ch != NULL) {
            changed = 0;
            channelLock();
            if (ch->rxOn == 1) {
                if (queueFree(ch->rxQueue) < 3) {
                    stats.channels[id].rxXoff++;
                    ch->rxOn = 0;
                    changed = 1;
                }
            } else {
                if (queueFree(ch->rxQueue) > 3) {
                    stats.channels[id].rxXon++;
                    ch->rxOn = 1;
                    changed = 1;
                }
            }
            channelUnlock();
            if (changed == 1)
                handlerWake(0);
        }
    }
}

void flowReceive(unsigned char version, unsigned char count) __asm__("FUN_08042700");
void flowReceive(unsigned char version, unsigned char count)
{
    flow_msg_t msg;
    channel_t *ch;
    unsigned char i;

    if ((optionsGet()->protocol & 0xf0) == (version & 0xf0)) {
        for (i = 0; i < count; i++) {
            halRead(sizeof(msg), &msg);
            ch = channelGet(msg.channel);
            if (ch != NULL) {
                if (msg.state <= 1) {
                    if (msg.channel == 0) {
                        if (msg.state == 1) {
                            if (!commIsOn()) {
                                commOn();
                                handlerWake(0);
                            }
                        } else {
                            commOff();
                        }
                    } else if (flowActive == 1) {
                        channelLock();
                        if (ch->txOn != msg.state) {
                            if (msg.state == 1) {
                                TRACE_DEBUG1("dev-ipc: XON for channel %u received", msg.channel);
                                stats.channels[msg.channel].txXon++;
                            } else {
                                TRACE_DEBUG1("dev-ipc: XOFF for channel %u received", msg.channel);
                                stats.channels[msg.channel].txXoff++;
                            }
                            ch->txOn = msg.state;
                        }
                        channelUnlock();
                    }
                }
                channelSetClients(ch, msg.clients);
            }
        }
    } else {
        TRACE_ERROR("dev-ipc: Version conflict (required: %02X, received: %02X", optionsGet()->protocol, version);
    }
}

void flowSend(unsigned char type) __asm__("FUN_08042ac0");
void flowSend(unsigned char type)
{
    options_t *opt = optionsGet();
    flow_msg_t msg;
    channel_t *ch;
    unsigned i;

    channelLock();
    msg.channel = ((opt->channels + 2) << 2) + 2;
    msg.clients = type;
    msg.state = opt->protocol;
    msg.count = opt->channels + 2;
    halWrite(sizeof(msg), &msg);
    for (i = 0; i < opt->channels + 2; i++) {
        msg.channel = i;
        ch = channelGet(i);
        if (ch != NULL) {
            msg.clients = listCount(ch->clients);
            msg.state = ch->rxOn;
        } else {
            msg.clients = 0;
            msg.state = 0;
        }
        msg.count = 0;
        halWrite(sizeof(msg), &msg);
    }
    channelUnlock();
    TRACE_DEBUG1("dev-ipc: Flow control message sent");
}
