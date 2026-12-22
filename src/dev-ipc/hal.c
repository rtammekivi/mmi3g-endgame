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

#define IRQ_RX 0x20
#define IRQ_ACK 0x80

typedef struct hal_regs {
    unsigned fifo;
    unsigned ctrl;
    unsigned intr;
    unsigned mask;
} hal_regs_t;

extern int interruptId __asm__("d_08051d4c");
extern struct sigevent *ackEvent __asm__("d_0805204c");
extern struct sigevent *rxEvent __asm__("d_08052050");
extern volatile unsigned *fpgaBase __asm__("d_08052054");
extern hal_regs_t regs __asm__("d_08052058");

typedef struct core_version {
    unsigned version;
    unsigned mask;
    unsigned size;
    int type;
} core_version_t;

extern const core_version_t coreVersions[2] __asm__("d_0804f2e8");

static int halReadVersion(unsigned *version, unsigned *date)
{
    unsigned i;

    if (fpgaBase[13] != 0) {
        regs.fifo = (unsigned)&fpgaBase[4];
        regs.ctrl = (unsigned)&fpgaBase[5];
        regs.intr = (unsigned)&fpgaBase[6];
        regs.mask = (unsigned)&fpgaBase[7];
        *version = fpgaBase[15] << 16 | fpgaBase[14] << 8 | fpgaBase[13];
        *date = *version;
    } else {
        regs.fifo = (unsigned)&fpgaBase[16];
        regs.ctrl = (unsigned)&fpgaBase[17];
        regs.intr = (unsigned)&fpgaBase[18];
        regs.mask = (unsigned)&fpgaBase[19];
        for (i = 0; i < 4; i++) {
            fpgaBase[20] = i;
            *version |= fpgaBase[20] << (24 - i * 8);
        }
        for (i = 0; i < 4; i++) {
            fpgaBase[20] = i + 4;
            *date |= fpgaBase[20] << (24 - i * 8);
        }
    }

    for (i = 0; i < 2; i++) {
        if (coreVersions[i].version == (*version & coreVersions[i].mask))
            return coreVersions[i].type;
    }
    return -1;
}

int halInit(void)
{
    hal_options_t *opt = halOptionsGet();
    unsigned version;
    unsigned date;
    unsigned size = 0;
    unsigned i;
    int type;
    int ret = 0;

    for (i = 0; i < 2; i++) {
        if (coreVersions[i].size > size)
            size = coreVersions[i].size;
    }
    if (fpgaAttach(opt->vendorId, opt->deviceId, opt->offset, size, opt->bar, (void **)&fpgaBase) != 0) {
        TRACE_ERROR("dev-ipc: Can't attach to PCI card");
    } else {
        version = 0;
        date = 0;
        if (opt->intr == -1)
            opt->intr = fpgaInterrupt();
        type = halReadVersion(&version, &date);
        TRACE_INFO("dev-ipc: PCI mem address: 0x%X", fpgaBase);
        TRACE_INFO("dev-ipc: PCI int vector:  %u", opt->intr);
        TRACE_INFO("dev-ipc: Core version:    %08X", version);
        TRACE_INFO("dev-ipc: Core date code:  %08X", date);
        if (type != -1) {
            InterruptDisable();
            out32(regs.mask, in32(regs.mask) & ~IRQ_RX);
            out32(regs.mask, in32(regs.mask) & ~IRQ_ACK);
            out32(regs.ctrl, IRQ_RX);
            out32(regs.ctrl, IRQ_ACK);
            InterruptEnable();
            ret = 1;
        } else {
            TRACE_ERROR("dev-ipc: Wrong core version (%08X)", version);
            for (i = 0; i < 2; i++)
                TRACE_ERROR("dev-ipc: Supported core version (%08X)", coreVersions[i].version);
        }
    }
    return ret;
}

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
        if (state & IRQ_ACK) {
            out32(regs.ctrl, IRQ_ACK);
            event = ackEvent;
        } else if (state & IRQ_RX) {
            out32(regs.ctrl, IRQ_RX);
            event = rxEvent;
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
    out32(regs.mask, in32(regs.mask) & ~IRQ_RX);
    out32(regs.mask, in32(regs.mask) & ~IRQ_ACK);
    out32(regs.ctrl, IRQ_RX);
    out32(regs.ctrl, IRQ_ACK);
    InterruptEnable();
    if (interruptId != -1) {
        if (InterruptDetach(interruptId) == -1)
            TRACE_ERROR("dev-ipc: Error ('%s') in detaching interrupt %i", strerror(errno), interruptId);
    }
    TRACE_INFO("dev-ipc: Interrupts detached");
}

void halSetRxEvent(struct sigevent *event, thread_t *thread)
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

void halSetAckEvent(struct sigevent *event, thread_t *thread)
{
    InterruptDisable();
    ackEvent = event;
    InterruptEnable();
}

void halClearAckEvent(void)
{
    InterruptDisable();
    ackEvent = NULL;
    InterruptEnable();
}

void halSetNackEvent(struct sigevent *event, thread_t *thread)
{
}

void halClearNackEvent(void)
{
}

void halSetErrorEvent(struct sigevent *event, thread_t *thread)
{
}

void halClearErrorEvent(void)
{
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

void halClearRxInterrupt(void)
{
    InterruptDisable();
    out32(regs.ctrl, IRQ_RX);
    InterruptEnable();
}

void halEnableAckInterrupt(void)
{
    InterruptDisable();
    out32(regs.mask, in32(regs.mask) | IRQ_ACK);
    InterruptEnable();
}

void halDisableAckInterrupt(void)
{
    InterruptDisable();
    out32(regs.mask, in32(regs.mask) & ~IRQ_ACK);
    InterruptEnable();
}

void halClearAckInterrupt(void)
{
    InterruptDisable();
    out32(regs.ctrl, IRQ_ACK);
    InterruptEnable();
}

void halEnableErrorInterrupt(void)
{
}

void halDisableErrorInterrupt(void)
{
}

void halClearErrorInterrupt(void)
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

void halStartWrite(unsigned repeat)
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

void halEndRead(void)
{
    out32(regs.ctrl, 0x40);
}

void halResetError(void)
{
}

void halEndWrite(void)
{
    out32(regs.ctrl, 0x10);
}

void halDumpRegs(void)
{
    printf("\nIPC register dump:\n");
    printf("rCTRL_B = 0x%02X\n", in32(regs.ctrl) & 0xff);
    printf("rINT_B  = 0x%02X\n", in32(regs.intr) & 0xff);
}
