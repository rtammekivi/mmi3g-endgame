#include <stdio.h>
#include <string.h>
#include <hw/inout.h>
#include <sys/neutrino.h>
#include <sys/siginfo.h>
#include "trace.h"
#include "options.h"
#include "stats.h"
#include "fpga.h"
#include "hal.h"

#define IRQ_TX 0x20
#define IRQ_RX 0x80

typedef struct hal_regs {
    unsigned fifo;
    unsigned ctrl;
    unsigned intr;
    unsigned mask;
} hal_regs_t;

extern int interruptId __asm__("d_08051d4c");
extern struct sigevent *rxEvent __asm__("d_0805204c");
extern struct sigevent *txEvent __asm__("d_08052050");
extern volatile unsigned *fpgaBase __asm__("d_08052054");
extern hal_regs_t regs __asm__("d_08052058");

const struct sigevent *halInterrupt(void *area, int id) __asm__("FUN_080436a0");
const struct sigevent *halInterrupt(void *area, int id)
{
    struct sigevent *event;
    unsigned start = ClockCycles() >> CLOCKCYCLES_INCR_BIT;
    unsigned time;
    unsigned char state;

    event = NULL;
    state = in32(regs.intr);
    if (state != 0) {
        if (state & IRQ_RX) {
            out32(regs.ctrl, IRQ_RX);
            event = rxEvent;
        } else if (state & IRQ_TX) {
            out32(regs.ctrl, IRQ_TX);
            event = txEvent;
        }
    }
    if (traceGetLevel(trace) > 4 && event != NULL) {
        time = (ClockCycles() >> CLOCKCYCLES_INCR_BIT) - start;
        stats.irqTotal += time;
        if (time < stats.irqMin)
            stats.irqMin = time;
        if (time > stats.irqMax)
            stats.irqMax = time;
    }
    return event;
}

int halAttachInterrupt(void)
{
    hal_options_t *opt = halOptionsGet();

    interruptId = InterruptAttach(opt->intr, halInterrupt, NULL, 0, _NTO_INTR_FLAGS_PROCESS | _NTO_INTR_FLAGS_TRK_MSK);
    if (interruptId == -1)
        TRACE_ERROR("dev-ipc: Error in attaching interrupt %u", opt->intr);
    else
        TRACE_INFO("dev-ipc: Interrupt %u attached", opt->intr);
    return interruptId;
}

void halDetachInterrupt(void)
{
    InterruptDisable();
    out32(regs.mask, in32(regs.mask) & ~IRQ_TX);
    out32(regs.mask, in32(regs.mask) & ~IRQ_RX);
    out32(regs.ctrl, IRQ_TX);
    out32(regs.ctrl, IRQ_RX);
    InterruptEnable();
    if (interruptId != -1) {
        if (InterruptDetach(interruptId) == -1)
            TRACE_ERROR("dev-ipc: Error ('%s') in detaching interrupt %i", strerror(errno), interruptId);
    }
    TRACE_INFO("dev-ipc: Interrupts detached");
}

void halSetTxEvent(struct sigevent *event)
{
    InterruptDisable();
    txEvent = event;
    InterruptEnable();
}

void halClearTxEvent(void)
{
    InterruptDisable();
    txEvent = NULL;
    InterruptEnable();
}

void halSetRxEvent(struct sigevent *event)
{
    InterruptDisable();
    rxEvent = event;
    InterruptEnable();
}

void halClearRxEvent(void)
{
    InterruptDisable();
    rxEvent = NULL;
    InterruptEnable();
}

void halStub1(void) __asm__("FUN_08043bc0");
void halStub1(void)
{
}

void halStub2(void) __asm__("FUN_08043be0");
void halStub2(void)
{
}

void halStub3(void) __asm__("FUN_08043c00");
void halStub3(void)
{
}

void halStub4(void) __asm__("FUN_08043c20");
void halStub4(void)
{
}

void halEnableTxInterrupt(void)
{
    InterruptDisable();
    out32(regs.mask, in32(regs.mask) | IRQ_TX);
    InterruptEnable();
}

void halDisableTxInterrupt(void)
{
    InterruptDisable();
    out32(regs.mask, in32(regs.mask) & ~IRQ_TX);
    InterruptEnable();
}

void halAckTxInterrupt(void)
{
    InterruptDisable();
    out32(regs.ctrl, IRQ_TX);
    InterruptEnable();
}

void halEnableRxInterrupt(void)
{
    InterruptDisable();
    out32(regs.mask, in32(regs.mask) | IRQ_RX);
    InterruptEnable();
}

void halDisableRxInterrupt(void)
{
    InterruptDisable();
    out32(regs.mask, in32(regs.mask) & ~IRQ_RX);
    InterruptEnable();
}

void halAckRxInterrupt(void)
{
    InterruptDisable();
    out32(regs.ctrl, IRQ_RX);
    InterruptEnable();
}

void halStub5(void) __asm__("FUN_08043dc0");
void halStub5(void)
{
}

void halStub6(void) __asm__("FUN_08043de0");
void halStub6(void)
{
}

void halStub7(void) __asm__("FUN_08043e00");
void halStub7(void)
{
}

void halStartRead(void)
{
    out32(regs.ctrl, 1);
}

void halRead(int len, void *buf)
{
    unsigned *p = buf;
    unsigned char *c;
    unsigned val;
    unsigned words;
    unsigned i;
    int rest;

    if (buf != NULL) {
        words = (unsigned)len >> 2;
        rest = len & 3;
        for (i = 0; i < words; i++) {
            val = *(volatile unsigned *)regs.fifo;
            *p = val;
            p++;
        }
        if (rest != 0) {
            val = *(volatile unsigned *)regs.fifo;
            c = (unsigned char *)p;
            *c = val;
            c++;
            if (rest > 1) {
                *c = val >> 8;
                c++;
            }
            if (rest > 2)
                *c = val >> 16;
        }
    }
}

void halEndRead(void)
{
    out32(regs.ctrl, 2);
}

void halWrite(int len, const void *buf)
{
    const char *p = buf;
    unsigned val;
    int words;
    int rest;
    int pos;
    int i;

    if (buf != NULL) {
        pos = 0;
        words = (unsigned)len >> 2;
        rest = len & 3;
        for (i = 0; i < words; i++) {
            out32(regs.fifo, p[pos + 3] << 24 | (unsigned char)p[pos + 2] << 16 | (unsigned char)p[pos + 1] << 8 |
                                 (unsigned char)p[pos]);
            pos += 4;
        }
        if (rest != 0) {
            val = (unsigned char)p[pos];
            if (rest > 1)
                val |= (unsigned char)p[pos + 1] << 8;
            if (rest > 2)
                val |= (unsigned char)p[pos + 2] << 16;
            out32(regs.fifo, val);
        }
    }
}

void halSendAck(void)
{
    out32(regs.ctrl, 0x40);
}

void halStub8(void) __asm__("FUN_08043f80");
void halStub8(void)
{
}

void halSendNack(void)
{
    out32(regs.ctrl, 0x10);
}

void halDumpRegs(void)
{
    printf("\nIPC register dump:\n");
    printf("rCTRL_B = 0x%02X\n", in32(regs.ctrl) & 0xff);
    printf("rINT_B  = 0x%02X\n", in32(regs.intr) & 0xff);
}
