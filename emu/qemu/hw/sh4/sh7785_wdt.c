/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "system/memory.h"
#include "system/runstate.h"
#include "system/reset.h"
#include "hw/sh4/sh7785.h"

#define WDTST 0x0
#define WDTCSR 0x4
#define WDTBST 0x8
#define WDTCNT 0x10

#define CSR_TME (1 << 7)
#define CSR_WT (1 << 6)
#define CSR_WOVF (1 << 4)

typedef struct {
    MemoryRegion iomem;
    QEMUTimer *timer;
    uint32_t st, csr, bst;
    int64_t start;
} SH7785WDT;

static void wdt_overflow(void *opaque)
{
    SH7785WDT *s = opaque;

    s->csr |= CSR_WOVF;
    qemu_log_mask(LOG_UNIMP, "sh7785-wdt: overflow, resetting\n");
    qemu_system_reset_request(SHUTDOWN_CAUSE_GUEST_RESET);
}

static const unsigned wdt_shift[8] = { 0, 2, 4, 5, 6, 7, 8, 10 };

static uint32_t wdt_count(SH7785WDT *s)
{
    if (!(s->csr & CSR_TME)) {
        return 0;
    }
    return muldiv64(qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) - s->start,
                    SH7785_PCK_HZ, NANOSECONDS_PER_SECOND) >>
           wdt_shift[s->csr & 7];
}

static void wdt_arm(SH7785WDT *s)
{
    uint64_t ticks = (uint64_t)s->st << wdt_shift[s->csr & 7];

    if ((s->csr & (CSR_TME | CSR_WT)) != (CSR_TME | CSR_WT)) {
        timer_del(s->timer);
        return;
    }
    timer_mod(s->timer, s->start +
              muldiv64(ticks, NANOSECONDS_PER_SECOND, SH7785_PCK_HZ));
}

static uint64_t wdt_read(void *opaque, hwaddr addr, unsigned size)
{
    SH7785WDT *s = opaque;

    switch (addr) {
    case WDTST:
        return s->st;
    case WDTCSR:
        return s->csr;
    case WDTBST:
        return s->bst;
    case WDTCNT:
        return wdt_count(s);
    }
    return 0;
}

static void wdt_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    SH7785WDT *s = opaque;
    uint32_t key = val >> 24, data = val & 0xffffff;

    switch (addr) {
    case WDTST:
        if (key == 0x5a) {
            s->st = data;
            s->start = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
        }
        break;
    case WDTCSR:
        if (key == 0xa5) {
            if ((data & CSR_TME) && !(s->csr & CSR_TME)) {
                s->start = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
            }
            s->csr = (data & 0xff & ~CSR_WOVF) | (s->csr & data & CSR_WOVF);
        }
        break;
    case WDTBST:
        if (key == 0x55) {
            s->bst = data;
        }
        break;
    }
    wdt_arm(s);
}

static const MemoryRegionOps wdt_ops = {
    .read = wdt_read,
    .write = wdt_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 4,
    .valid.max_access_size = 4,
};

static void wdt_reset(void *opaque)
{
    SH7785WDT *s = opaque;

    timer_del(s->timer);
    s->st = s->bst = 0;
    s->csr = 0;
}

MemoryRegion *sh7785_wdt_init(void)
{
    SH7785WDT *s = g_new0(SH7785WDT, 1);

    s->timer = timer_new_ns(QEMU_CLOCK_VIRTUAL, wdt_overflow, s);
    memory_region_init_io(&s->iomem, NULL, &wdt_ops, s, "sh7785-wdt", 0x14);
    qemu_register_reset(wdt_reset, s);
    return &s->iomem;
}
