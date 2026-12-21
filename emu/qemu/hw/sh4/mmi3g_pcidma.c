/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "hw/core/irq.h"
#include "hw/pci/pci_device.h"
#include "system/memory.h"
#include "hw/sh4/mmi3g.h"

#define NR_CHAN 4
#define CHAN_BASE 0x400
#define CHAN_SIZE 0x40
#define CHAN_IRQ 3

#define CCR_WB2PCI (1u << 31)
#define CCR_ENABLE (1u << 30)
#define CCR_WBA_INCR (1u << 29)
#define CCR_PCA_INCR (1u << 28)
#define CCR_OWN (1u << 26)
#define CCR_ERROR (1u << 24)
#define CCR_LEN 0xffffff

static const uint8_t version[8] = { 0x40, 0x01, 0x01, 0x00, 0x08, 0x36, 0x5a };

typedef struct {
    struct MMI3GPciDma *dma;
    QEMUTimer *timer;
    uint32_t ccr, wba, pca, nda, cda, ie, st, mask;
} DmaChan;

struct MMI3GPciDma {
    MemoryRegion iomem;
    MemoryRegion *bar;
    AddressSpace wb;
    PCIDevice *pci;
    qemu_irq irq;
    uint32_t ctl, idx;
    DmaChan ch[NR_CHAN];
};

static void dma_update(MMI3GPciDma *s)
{
    bool level = false;

    for (int i = 0; i < NR_CHAN; i++) {
        level |= s->ch[i].ie && s->ch[i].st;
    }
    qemu_set_irq(s->irq, level);
}

static MemTxResult wb_read(MMI3GPciDma *s, uint32_t addr, uint32_t *v)
{
    MemTxResult r;

    *v = address_space_ldl_le(&s->wb, s->bar->addr + addr,
                              MEMTXATTRS_UNSPECIFIED, &r);
    return r;
}

static MemTxResult wb_write(MMI3GPciDma *s, uint32_t addr, uint32_t v)
{
    MemTxResult r;

    address_space_stl_le(&s->wb, s->bar->addr + addr, v,
                         MEMTXATTRS_UNSPECIFIED, &r);
    return r;
}

static void dma_run(void *opaque)
{
    DmaChan *c = opaque;
    MMI3GPciDma *s = c->dma;
    uint32_t len = c->ccr & CCR_LEN;
    g_autofree uint8_t *buf = g_malloc(len);
    bool to_pci = c->ccr & CCR_WB2PCI;
    bool pca_incr = c->ccr & CCR_PCA_INCR;
    MemTxResult r = MEMTX_OK;
    uint32_t n = 0, v;

    if (!to_pci) {
        r = pci_dma_read(s->pci, c->pca, buf, pca_incr ? len : 4);
        for (uint32_t i = 4; i < len && !pca_incr && r == MEMTX_OK; i += 4) {
            r = pci_dma_read(s->pci, c->pca, buf + i, 4);
        }
    }
    while (n < len && r == MEMTX_OK) {
        if (to_pci) {
            r = wb_read(s, c->wba, &v);
            stl_le_p(buf + n, v);
        } else {
            r = wb_write(s, c->wba, ldl_le_p(buf + n));
        }
        if (r != MEMTX_OK) {
            break;
        }
        n += 4;
        if (c->ccr & CCR_WBA_INCR) {
            c->wba += 4;
        }
    }
    if (to_pci && n) {
        MemTxResult w = pci_dma_write(s->pci, c->pca, buf, pca_incr ? n : 4);

        for (uint32_t i = 4; i < n && !pca_incr && w == MEMTX_OK; i += 4) {
            w = pci_dma_write(s->pci, c->pca, buf + i, 4);
        }
        if (w != MEMTX_OK) {
            r = w;
        }
    }
    if (pca_incr) {
        c->pca += n;
    }
    c->ccr = (c->ccr & ~CCR_LEN) | (len - n);
    if (r == MEMTX_ERROR) {
        timer_mod(c->timer, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) + 10000);
        return;
    }
    c->ccr &= ~(CCR_OWN | CCR_LEN);
    if (r != MEMTX_OK) {
        c->ccr |= CCR_ERROR;
    }
    if (c->ie) {
        c->st = 1;
    }
    dma_update(s);
}

static uint64_t dma_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GPciDma *s = opaque;

    if (addr >= CHAN_BASE && addr < CHAN_BASE + NR_CHAN * CHAN_SIZE) {
        DmaChan *c = &s->ch[(addr - CHAN_BASE) / CHAN_SIZE];

        switch (addr % CHAN_SIZE) {
        case 0x00:
            return c->ccr;
        case 0x04:
            return c->wba;
        case 0x08:
            return c->pca;
        case 0x0c:
            return c->nda;
        case 0x10:
            return c->cda;
        case 0x14:
            return c->ie;
        case 0x18:
            return c->st;
        case 0x1c:
            return c->mask;
        case 0x20:
            return CHAN_IRQ;
        }
        return 0;
    }
    switch (addr) {
    case 0x00:
        return s->ctl;
    case 0x08:
        return NR_CHAN;
    case 0x0c:
        return s->idx < sizeof(version) ? version[s->idx] : 0;
    }
    qemu_log_mask(LOG_UNIMP, "pcidma: read 0x%03" HWADDR_PRIx "\n", addr);
    return 0;
}

static void dma_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GPciDma *s = opaque;

    if (addr >= CHAN_BASE && addr < CHAN_BASE + NR_CHAN * CHAN_SIZE) {
        DmaChan *c = &s->ch[(addr - CHAN_BASE) / CHAN_SIZE];

        switch (addr % CHAN_SIZE) {
        case 0x00:
            if (c->ccr & CCR_OWN) {
                timer_del(c->timer);
            }
            c->ccr = val;
            if ((val & (CCR_OWN | CCR_ENABLE)) == (CCR_OWN | CCR_ENABLE)) {
                timer_mod(c->timer, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) +
                          (val & CCR_LEN) * 10);
            }
            break;
        case 0x04:
            c->wba = val;
            break;
        case 0x08:
            c->pca = val;
            break;
        case 0x0c:
            c->nda = val;
            break;
        case 0x14:
            c->ie = val;
            break;
        case 0x18:
            c->st &= ~val;
            break;
        case 0x1c:
            c->mask = val;
            break;
        }
        dma_update(s);
        return;
    }
    switch (addr) {
    case 0x00:
        s->ctl = val & ~1;
        return;
    case 0x0c:
        s->idx = val;
        return;
    }
    qemu_log_mask(LOG_UNIMP, "pcidma: write 0x%03" HWADDR_PRIx " = 0x%"
                  PRIx64 "\n", addr, val);
}

static const MemoryRegionOps dma_ops = {
    .read = dma_read,
    .write = dma_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .impl.min_access_size = 4,
    .impl.max_access_size = 4,
};

MMI3GPciDma *mmi3g_pcidma_init(Object *owner, MemoryRegion *bar, hwaddr base,
                               PCIDevice *pci, qemu_irq irq)
{
    MMI3GPciDma *s = g_new0(MMI3GPciDma, 1);

    s->bar = bar;
    address_space_init(&s->wb, bar, "fpga-wb");
    s->pci = pci;
    s->irq = irq;
    for (int i = 0; i < NR_CHAN; i++) {
        s->ch[i].dma = s;
        s->ch[i].timer = timer_new_ns(QEMU_CLOCK_VIRTUAL, dma_run, &s->ch[i]);
    }
    memory_region_init_io(&s->iomem, owner, &dma_ops, s, "fpga-pcidma",
                          0x800);
    memory_region_add_subregion(bar, base, &s->iomem);
    return s;
}

void mmi3g_pcidma_reset(MMI3GPciDma *s)
{
    s->ctl = 0;
    for (int i = 0; i < NR_CHAN; i++) {
        DmaChan *c = &s->ch[i];

        timer_del(c->timer);
        c->ccr = c->wba = c->pca = c->nda = c->cda = 0;
        c->ie = c->st = c->mask = 0;
    }
    dma_update(s);
}
