/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/main-loop.h"
#include "hw/core/irq.h"
#include "system/address-spaces.h"
#include "system/memory.h"
#include "hw/sh4/sh7785.h"

#define NR_CH 6

#define CHCR_DE  (1u << 0)
#define CHCR_TE  (1u << 1)
#define CHCR_IE  (1u << 2)
#define CHCR_RS(v) (((v) >> 8) & 0xf)
#define CHCR_SM(v) (((v) >> 12) & 3)
#define CHCR_DM(v) (((v) >> 14) & 3)
#define RS_AUTO 4

#define DMAOR_DME  (1u << 0)
#define DMAOR_NMIF (1u << 1)
#define DMAOR_AE   (1u << 2)

static const uint16_t ch_off[NR_CH] = { 0x20, 0x30, 0x40, 0x50, 0x70, 0x80 };

typedef struct {
    uint32_t sar, dar, tcr, chcr;
    qemu_irq irq;
} DMACChannel;

struct SH7785DMAC {
    MemoryRegion iomem;
    DMACChannel ch[NR_CH];
    uint16_t dmaor;
    uint16_t dmars[3];
    uint32_t other[0x200 / 4];
    QEMUBH *bh;
    int first;
};

static unsigned unit_size(uint32_t chcr)
{
    static const unsigned sizes[8] = { 1, 2, 4, 16, 32, 0, 0, 0 };

    return sizes[((chcr >> 3) & 3) | ((chcr >> 18) & 4)];
}

static void ch_update(DMACChannel *c)
{
    qemu_set_irq(c->irq, (c->chcr & (CHCR_TE | CHCR_IE)) ==
                 (CHCR_TE | CHCR_IE));
}

static int32_t step(unsigned mode, unsigned n)
{
    return mode == 1 ? n : mode == 2 ? -(int32_t)n : 0;
}

static void ch_run(SH7785DMAC *s, int i)
{
    DMACChannel *c = &s->ch[i];
    unsigned n = unit_size(c->chcr);
    uint32_t count = c->tcr & 0xffffff;
    uint8_t buf[32];

    if (!n) {
        qemu_log_mask(LOG_GUEST_ERROR, "sh7785-dmac: ch%d bad size, CHCR "
                      "0x%08x\n", s->first + i, c->chcr);
        s->dmaor |= DMAOR_AE;
        return;
    }
    if (CHCR_RS(c->chcr) != RS_AUTO) {
        qemu_log_mask(LOG_UNIMP, "sh7785-dmac: ch%d request source %u\n",
                      s->first + i, CHCR_RS(c->chcr));
        return;
    }
    if (!count) {
        count = 0x1000000;
    }
    for (uint32_t k = 0; k < count; k++) {
        address_space_read(&address_space_memory, c->sar,
                           MEMTXATTRS_UNSPECIFIED, buf, n);
        address_space_write(&address_space_memory, c->dar,
                            MEMTXATTRS_UNSPECIFIED, buf, n);
        c->sar += step(CHCR_SM(c->chcr), n);
        c->dar += step(CHCR_DM(c->chcr), n);
    }
    c->tcr = 0;
    c->chcr |= CHCR_TE;
    ch_update(c);
}

static bool ch_ready(SH7785DMAC *s, DMACChannel *c)
{
    return (s->dmaor & (DMAOR_DME | DMAOR_NMIF | DMAOR_AE)) == DMAOR_DME &&
           (c->chcr & (CHCR_DE | CHCR_TE)) == CHCR_DE;
}

static void dmac_bh(void *opaque)
{
    SH7785DMAC *s = opaque;

    for (int i = 0; i < NR_CH; i++) {
        if (ch_ready(s, &s->ch[i])) {
            ch_run(s, i);
        }
    }
}

static int ch_of(hwaddr addr, hwaddr *reg)
{
    for (int i = 0; i < NR_CH; i++) {
        if (addr >= ch_off[i] && addr < ch_off[i] + 0x10) {
            *reg = addr - ch_off[i];
            return i;
        }
    }
    return -1;
}

static uint64_t dmac_read(void *opaque, hwaddr addr, unsigned size)
{
    SH7785DMAC *s = opaque;
    hwaddr reg;
    int i = ch_of(addr, &reg);

    if (i >= 0) {
        DMACChannel *c = &s->ch[i];

        switch (reg) {
        case 0x0:
            return c->sar;
        case 0x4:
            return c->dar;
        case 0x8:
            return c->tcr;
        case 0xc:
            return c->chcr;
        }
    }
    if (addr == 0x60) {
        return s->dmaor;
    }
    if (addr >= 0x1000 && addr < 0x1006) {
        return s->dmars[(addr - 0x1000) / 2];
    }
    if (addr < sizeof(s->other)) {
        qemu_log_mask(LOG_UNIMP, "sh7785-dmac: read 0x%03" HWADDR_PRIx "\n",
                      addr);
        return s->other[addr / 4];
    }
    return 0;
}

static void dmac_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    SH7785DMAC *s = opaque;
    hwaddr reg;
    int i = ch_of(addr, &reg);

    if (i >= 0) {
        DMACChannel *c = &s->ch[i];

        switch (reg) {
        case 0x0:
            c->sar = val;
            return;
        case 0x4:
            c->dar = val;
            return;
        case 0x8:
            c->tcr = val & 0xffffff;
            return;
        case 0xc:
            c->chcr = (val & ~CHCR_TE) | (c->chcr & val & CHCR_TE);
            ch_update(c);
            if (ch_ready(s, c)) {
                qemu_bh_schedule(s->bh);
            }
            return;
        }
    }
    if (addr == 0x60) {
        s->dmaor = (val & ~(DMAOR_NMIF | DMAOR_AE)) |
                   (s->dmaor & val & (DMAOR_NMIF | DMAOR_AE));
        qemu_bh_schedule(s->bh);
        return;
    }
    if (addr >= 0x1000 && addr < 0x1006) {
        s->dmars[(addr - 0x1000) / 2] = val;
        return;
    }
    if (addr < sizeof(s->other)) {
        qemu_log_mask(LOG_UNIMP, "sh7785-dmac: write 0x%03" HWADDR_PRIx
                      " = 0x%" PRIx64 "\n", addr, val);
        s->other[addr / 4] = val;
    }
}

static const MemoryRegionOps dmac_ops = {
    .read = dmac_read,
    .write = dmac_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 2,
    .valid.max_access_size = 4,
};

SH7785DMAC *sh7785_dmac_init(MemoryRegion *sysmem, hwaddr base, int first,
                             qemu_irq *irqs)
{
    SH7785DMAC *s = g_new0(SH7785DMAC, 1);

    s->first = first;
    for (int i = 0; i < NR_CH; i++) {
        s->ch[i].irq = irqs[i];
    }
    s->bh = qemu_bh_new(dmac_bh, s);
    memory_region_init_io(&s->iomem, NULL, &dmac_ops, s, "sh7785-dmac",
                          0x2000);
    memory_region_add_subregion(sysmem, base, &s->iomem);
    return s;
}
