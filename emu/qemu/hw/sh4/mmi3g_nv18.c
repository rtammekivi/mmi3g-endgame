/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qemu/units.h"
#include "qapi/error.h"
#include "qemu/main-loop.h"
#include "qemu/rcu.h"
#include "qemu/thread.h"
#include "hw/pci/pci_device.h"
#include "hw/core/qdev-properties.h"
#include "hw/sh4/mmi3g.h"
#include "hw/sh4/mmi3g_nv18.h"
#include "qemu/module.h"
#include "qom/object.h"

OBJECT_DECLARE_SIMPLE_TYPE(MMI3GNV18, MMI3G_NV18)

#define REGS_SIZE (16 * MiB)
#define VRAM_SIZE (128 * MiB)

#define PMC_BOOT_0 0x000000
#define PTIMER_TIME_0 0x009400
#define PTIMER_TIME_1 0x009410
#define PFB_CSTATUS 0x10020c
#define USER_BASE 0x800000
#define USER_END 0xa00000
#define USER_DMA_PUT 0x40
#define USER_DMA_GET 0x44
#define USER_REF 0x48
#define PFIFO_CACHE_ERROR 0x002080
#define PFIFO_CACHE1_PUSH1 0x003204
#define PFIFO_CACHE1_STATUS 0x003214
#define PFIFO_CACHE1_DMA_PUSH 0x003220
#define PFIFO_CACHE1_DMA_INSTANCE 0x00322c
#define PFIFO_CACHE1_DMA_CTL 0x003230
#define PRAMIN 0x700000
#define RAMHT 0x10000
#define RAMHT_ENTRIES 2048
#define RAMFC 0x14000
#define RAMFC_SIZE 64
#define NV18_BOOT_0 0x018000a2
#define FB_SIZE VRAM_SIZE
#define NR_CHANNELS NV18_NR_CHANNELS
#define NR_SUBCH 8
#define KICKS 1024

#define PMC_INTR_0 0x000100
#define PMC_INTR_EN_0 0x000140
#define PMC_INTR_PGRAPH (1u << 12)
#define PMC_INTR_PCRTC(h) (1u << (24 + (h)))
#define PMC_INTR_PMEDIA (1u << 4)
#define PME_BASE 0x200000
#define PME_END 0x201000
#define PCRTC_INTR(h) (0x600100 + (h) * 0x2000)
#define PCRTC_INTR_EN(h) (0x600140 + (h) * 0x2000)
#define PCRTC_RASTER(h) (0x600808 + (h) * 0x2000)
#define VGA_STATUS(h) (0x6013da + (h) * 0x2000)
#define FRAME_NS (NANOSECONDS_PER_SECOND / 60)
#define LINES 525
#define ACTIVE_LINES 480
#define PGRAPH_INTR 0x400100
#define PGRAPH_NOTIFY 0x400718
#define PGRAPH_FIFO 0x400720
#define PGRAPH_NSOURCE 0x400108
#define PGRAPH_INTR_EN 0x400140
#define PGRAPH_TRAPPED_ADDR 0x400704
#define PGRAPH_TRAPPED_DATA 0x400708
#define PGRAPH_INTR_NOTIFY 1
#define PGRAPH_CTX_USER 0x400148
#define PGRAPH_CTX_SWITCH(n) (0x40014c + ((n) - 1) * 4)
#define PGRAPH_CTX_CACHE(n, subc) (0x400160 + ((n) - 1) * 0x20 + (subc) * 4)

#define MTHD_OBJECT 0x0000
#define MTHD_SET_REF 0x0050
#define MTHD_NOTIFY 0x0104
#define MTHD_SET_DMA_NOTIFY 0x0180

#define DMA_TARGET_VRAM 0

typedef struct {
    uint32_t handle, inst, class;
    uint32_t notify_pending;
} SubChannel;

typedef struct {
    uint32_t get, put, call_ret, ref, mthd, subc, count;
    bool ninc;
    SubChannel sub[NR_SUBCH];
} Channel;

static const struct {
    hwaddr index;
    unsigned bank;
} vga_ports[] = {
    { 0x0c03c4, 0 },
    { 0x0c03ce, 1 },
    { 0x6013d4, 2 },
    { 0x6033d4, 3 },
};

typedef struct {
    unsigned chid;
    uint32_t put;
} Kick;

struct MMI3GNV18 {
    PCIDevice parent_obj;

    bool async;
    QemuThread thread;
    QemuMutex lock;
    QemuCond work, done;
    Kick kick[KICKS];
    unsigned kick_rd, kick_n;
    QEMUBH *irq_bh;

    MemoryRegion regs, vram;
    uint8_t *store;
    uint8_t vga_index[4], vga[4][256];
    Channel ch[NR_CHANNELS];
    uint32_t pgraph_intr, crtc_intr[2];
    QEMUTimer *vblank;
    int64_t vblank_frame;
    NV18Gr *gr;
    NV18Disp *disp;
    NV18Video *video;
    MMI3GNV18I2C *i2c;
};

static uint32_t pmc_intr(MMI3GNV18 *s)
{
    uint32_t v = qatomic_load_acquire(&s->pgraph_intr) ? PMC_INTR_PGRAPH : 0;

    if (nv18_video_pending(s->video)) {
        v |= PMC_INTR_PMEDIA;
    }

    for (int h = 0; h < 2; h++) {
        if (s->crtc_intr[h]) {
            v |= PMC_INTR_PCRTC(h);
        }
    }
    return v;
}

static void nv18_update_irq(MMI3GNV18 *s)
{
    bool pending = (qatomic_load_acquire(&s->pgraph_intr) &
                    ldl_le_p(s->store + PGRAPH_INTR_EN)) ||
                   nv18_video_pending(s->video);

    for (int h = 0; h < 2; h++) {
        pending |= s->crtc_intr[h] & ldl_le_p(s->store + PCRTC_INTR_EN(h));
    }
    pci_set_irq(PCI_DEVICE(s), pending &&
                (ldl_le_p(s->store + PMC_INTR_EN_0) & 1));
}

static void vblank_sync(MMI3GNV18 *s)
{
    int64_t frame = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) / FRAME_NS;

    if (frame > s->vblank_frame) {
        s->crtc_intr[0] |= 1;
        s->crtc_intr[1] |= 1;
        s->vblank_frame = frame;
    }
}

static void vblank_arm(MMI3GNV18 *s)
{
    bool on = (ldl_le_p(s->store + PCRTC_INTR_EN(0)) |
               ldl_le_p(s->store + PCRTC_INTR_EN(1))) & 1;

    if (on) {
        timer_mod(s->vblank, (s->vblank_frame + 1) * FRAME_NS);
    } else {
        timer_del(s->vblank);
    }
}

static void nv18_vblank(void *opaque)
{
    MMI3GNV18 *s = opaque;

    vblank_sync(s);
    nv18_update_irq(s);
    vblank_arm(s);
}

static unsigned raster_line(void)
{
    return qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) % FRAME_NS * LINES / FRAME_NS;
}

static uint32_t pramin_rd(MMI3GNV18 *s, uint32_t off)
{
    return off + 4 <= REGS_SIZE - PRAMIN ? ldl_le_p(s->store + PRAMIN + off) : 0;
}

static void pramin_wr(MMI3GNV18 *s, uint32_t off, uint32_t val)
{
    if (off + 4 <= REGS_SIZE - PRAMIN) {
        stl_le_p(s->store + PRAMIN + off, val);
    }
}

static bool dma_addr(MMI3GNV18 *s, uint32_t inst, uint32_t off,
                     uint64_t *addr, bool *vram)
{
    uint32_t w0 = pramin_rd(s, inst);
    uint32_t limit = pramin_rd(s, inst + 4);
    uint32_t pos = off + (w0 >> 20);
    uint32_t pte;

    if (off > limit) {
        return false;
    }
    pte = pramin_rd(s, inst + 8 + ((w0 & 0x2000) ? 0 : (pos >> 12) * 4));
    *addr = (pte & ~0xfffu) + ((w0 & 0x2000) ? pos : (pos & 0xfff));
    *vram = ((w0 >> 16) & 3) == DMA_TARGET_VRAM;
    return true;
}

static bool dma_read32(MMI3GNV18 *s, uint32_t inst, uint32_t off, uint32_t *v)
{
    uint64_t addr;
    bool vram;
    uint8_t b[4];

    if (!dma_addr(s, inst, off, &addr, &vram)) {
        return false;
    }
    if (vram) {
        if (addr + 4 > VRAM_SIZE) {
            return false;
        }
        memcpy(b, memory_region_get_ram_ptr(&s->vram) + addr, 4);
    } else if (pci_dma_read(PCI_DEVICE(s), addr, b, 4)) {
        return false;
    }
    *v = ldl_le_p(b);
    return true;
}

static void dma_write(MMI3GNV18 *s, uint32_t inst, uint32_t off,
                      const uint8_t *buf, unsigned len)
{
    uint64_t addr;
    bool vram;

    if (!dma_addr(s, inst, off, &addr, &vram)) {
        return;
    }
    if (vram) {
        if (addr + len <= VRAM_SIZE) {
            memcpy(memory_region_get_ram_ptr(&s->vram) + addr, buf, len);
            memory_region_set_dirty(&s->vram, addr, len);
        }
    } else {
        pci_dma_write(PCI_DEVICE(s), addr, buf, len);
    }
}

static uint32_t ramht_lookup(MMI3GNV18 *s, unsigned chid, uint32_t handle)
{
    for (unsigned i = 0; i < RAMHT_ENTRIES; i++) {
        uint32_t ctx = pramin_rd(s, RAMHT + i * 8 + 4);

        if (pramin_rd(s, RAMHT + i * 8) == handle && (ctx & 0x80000000) &&
            ((ctx >> 24) & 0x1f) == chid) {
            return ctx;
        }
    }
    return 0;
}

uint32_t nv18_obj_inst(MMI3GNV18 *s, unsigned chid, uint32_t handle)
{
    return (ramht_lookup(s, chid, handle) & 0xffff) << 4;
}

bool nv18_dma_addr(MMI3GNV18 *s, uint32_t inst, uint32_t off,
                   uint64_t *addr, bool *vram)
{
    return dma_addr(s, inst, off, addr, vram);
}

uint32_t nv18_inst_class(MMI3GNV18 *s, uint32_t inst)
{
    return inst ? pramin_rd(s, inst) & 0xfff : 0;
}

bool nv18_dma_rw(MMI3GNV18 *s, uint32_t inst, uint32_t off, void *buf,
                 uint32_t len, bool write)
{
    uint8_t *b = buf;

    while (len) {
        uint32_t n = MIN(len, 0x1000 - (off & 0xfff));
        uint64_t addr;
        bool vram;

        if (!inst || !dma_addr(s, inst, off + n - 1, &addr, &vram) ||
            !dma_addr(s, inst, off, &addr, &vram)) {
            return false;
        }
        if (vram) {
            if (addr + n > VRAM_SIZE) {
                return false;
            }
            if (write) {
                memcpy(memory_region_get_ram_ptr(&s->vram) + addr, b, n);
                memory_region_set_dirty(&s->vram, addr, n);
            } else {
                memcpy(b, memory_region_get_ram_ptr(&s->vram) + addr, n);
            }
        } else if (write) {
            pci_dma_write(PCI_DEVICE(s), addr, b, n);
        } else {
            pci_dma_read(PCI_DEVICE(s), addr, b, n);
        }
        b += n;
        off += n;
        len -= n;
    }
    return true;
}

uint32_t nv18_reg(MMI3GNV18 *s, hwaddr addr)
{
    return ldl_le_p(s->store + addr);
}

void nv18_set_reg(MMI3GNV18 *s, hwaddr addr, uint32_t val)
{
    stl_le_p(s->store + addr, val);
}

void nv18_irq_update(MMI3GNV18 *s)
{
    nv18_update_irq(s);
}

uint8_t nv18_crtc(MMI3GNV18 *s, unsigned head, uint8_t index)
{
    return s->vga[2 + head][index];
}

MemoryRegion *nv18_vram(MMI3GNV18 *s)
{
    return &s->vram;
}

static void write_notifier(MMI3GNV18 *s, uint32_t inst)
{
    uint64_t ns = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
    uint8_t n[16];

    stq_le_p(n, ns);
    stl_le_p(n + 8, 0);
    stl_le_p(n + 12, 0);
    dma_write(s, inst, 0, n, 12);
    smp_wmb();
    dma_write(s, inst, 12, n + 12, 4);
}

static void pgraph_load_ctx(MMI3GNV18 *s, unsigned chid, unsigned subc,
                            SubChannel *sc)
{
    for (int n = 1; n <= 3; n++) {
        uint32_t w = pramin_rd(s, sc->inst + (n - 1) * 4);

        stl_le_p(s->store + PGRAPH_CTX_SWITCH(n), w);
        stl_le_p(s->store + PGRAPH_CTX_CACHE(n, subc), w);
    }
    stl_le_p(s->store + PGRAPH_CTX_SWITCH(4), sc->inst >> 4);
    stl_le_p(s->store + PGRAPH_CTX_CACHE(4, subc), sc->inst >> 4);
    stl_le_p(s->store + PGRAPH_CTX_USER, chid << 24 | subc << 13);
}

static void do_notify(MMI3GNV18 *s, unsigned chid, unsigned subc,
                      SubChannel *sc, uint32_t mthd, uint32_t val)
{
    uint32_t dma = pramin_rd(s, sc->inst + 4) >> 16 << 4;

    qemu_log_mask(LOG_UNIMP, "nv18: notify obj 0x%x dma 0x%x mode %u\n",
                  sc->inst, dma, sc->notify_pending - 1);
    if (dma) {
        write_notifier(s, dma);
    }
    if ((sc->notify_pending - 1) & 1) {
        pgraph_load_ctx(s, chid, subc, sc);
        stl_le_p(s->store + PGRAPH_NOTIFY, 0x110000);
        stl_le_p(s->store + PGRAPH_FIFO,
                 ldl_le_p(s->store + PGRAPH_FIFO) & ~1u);
        stl_le_p(s->store + PGRAPH_NSOURCE, 1);
        stl_le_p(s->store + PGRAPH_TRAPPED_ADDR,
                 chid << 20 | subc << 16 | mthd);
        stl_le_p(s->store + PGRAPH_TRAPPED_DATA, val);
        qatomic_or(&s->pgraph_intr, PGRAPH_INTR_NOTIFY);
        if (s->async) {
            qemu_bh_schedule(s->irq_bh);
        } else {
            nv18_update_irq(s);
        }
    }
}

static void fifo_method(MMI3GNV18 *s, unsigned chid, unsigned subc,
                        uint32_t mthd, uint32_t val)
{
    SubChannel *sc = &s->ch[chid].sub[subc];
    uint32_t ctx;

    qemu_log_mask(LOG_UNIMP, "nv18: ch%u sub%u class 0x%03x mthd 0x%04x = "
                  "0x%08x\n", chid, subc, sc->class, mthd, val);
    switch (mthd) {
    case MTHD_OBJECT:
        ctx = ramht_lookup(s, chid, val);
        sc->handle = val;
        sc->inst = (ctx & 0xffff) << 4;
        sc->class = ctx ? pramin_rd(s, sc->inst) & 0xfff : 0;
        return;
    case MTHD_SET_REF:
        qatomic_set(&s->ch[chid].ref, val);
        return;
    case MTHD_SET_DMA_NOTIFY:
        ctx = ramht_lookup(s, chid, val);
        if (sc->inst) {
            pramin_wr(s, sc->inst + 4,
                      (pramin_rd(s, sc->inst + 4) & 0xffff) |
                      (ctx & 0xffff) << 16);
        }
        return;
    }
    if (sc->notify_pending) {
        do_notify(s, chid, subc, sc, mthd, val);
        sc->notify_pending = 0;
    }
    if (mthd == MTHD_NOTIFY) {
        sc->notify_pending = val + 1;
    }
    nv18_gr_method(s->gr, chid, sc->class, mthd, val);
}

static uint32_t channel_pushbuf(MMI3GNV18 *s, unsigned chid)
{
    uint32_t push1 = ldl_le_p(s->store + PFIFO_CACHE1_PUSH1);

    if ((push1 & 0x100) && (push1 & 0x1f) == chid) {
        return (ldl_le_p(s->store + PFIFO_CACHE1_DMA_INSTANCE) & 0xffff) << 4;
    }
    return (pramin_rd(s, RAMFC + chid * RAMFC_SIZE + 0xc) & 0xffff) << 4;
}

static void set_get(MMI3GNV18 *s, unsigned chid)
{
    uint8_t *p = s->store + USER_BASE + chid * 0x10000 + USER_DMA_GET;

    qatomic_store_release((uint32_t *)p, cpu_to_le32(s->ch[chid].get));
}

static void fifo_run(MMI3GNV18 *s, unsigned chid, uint32_t put)
{
    Channel *c = &s->ch[chid];
    uint32_t inst = channel_pushbuf(s, chid);
    uint32_t hdr;
    unsigned budget = 1 << 20;

    while (c->get != put && budget-- &&
           (ldl_le_p(s->store + PGRAPH_FIFO) & 1)) {
        if (!dma_read32(s, inst, c->get, &hdr)) {
            qemu_log_mask(LOG_GUEST_ERROR, "nv18: ch%u pushbuf read fault "
                          "at 0x%x\n", chid, c->get);
            break;
        }
        if (c->count) {
            c->get += 4;
            c->count--;
            fifo_method(s, chid, c->subc, c->mthd, hdr);
            if (!c->ninc) {
                c->mthd += 4;
            }
            set_get(s, chid);
        } else if ((hdr & 0xe0000003) == 0x20000000) {
            c->get = hdr & 0x1ffffffc;
        } else if ((hdr & 3) == 1) {
            c->get = hdr & ~3u;
        } else if ((hdr & 3) == 2) {
            c->call_ret = c->get + 4;
            c->get = hdr & ~3u;
        } else if (hdr == 0x00020000) {
            c->get = c->call_ret;
        } else {
            c->mthd = hdr & 0x1ffc;
            c->subc = (hdr >> 13) & 7;
            c->count = (hdr >> 18) & 0x7ff;
            c->ninc = hdr & 0x40000000;
            c->get += 4;
        }
    }
    set_get(s, chid);
}

static void *gpu_thread(void *opaque)
{
    MMI3GNV18 *s = opaque;

    rcu_register_thread();
    qemu_mutex_lock(&s->lock);
    for (;;) {
        Kick k;

        while (!s->kick_n) {
            qemu_cond_wait(&s->work, &s->lock);
        }
        k = s->kick[s->kick_rd];
        qemu_mutex_unlock(&s->lock);
        fifo_run(s, k.chid, k.put);
        qemu_mutex_lock(&s->lock);
        s->kick_rd = (s->kick_rd + 1) % KICKS;
        s->kick_n--;
        qemu_cond_broadcast(&s->done);
    }
    return NULL;
}

static void fifo_kick(MMI3GNV18 *s, unsigned chid)
{
    Kick k = { chid, s->ch[chid].put };

    if (!s->async) {
        fifo_run(s, k.chid, k.put);
        return;
    }
    qemu_mutex_lock(&s->lock);
    while (s->kick_n == KICKS) {
        qemu_cond_wait(&s->done, &s->lock);
    }
    s->kick[(s->kick_rd + s->kick_n++) % KICKS] = k;
    qemu_cond_signal(&s->work);
    qemu_mutex_unlock(&s->lock);
}

static void gpu_drain(MMI3GNV18 *s)
{
    if (!s->async) {
        return;
    }
    qemu_mutex_lock(&s->lock);
    while (s->kick_n) {
        qemu_cond_wait(&s->done, &s->lock);
    }
    qemu_mutex_unlock(&s->lock);
}

static bool engine_reg(hwaddr addr)
{
    return (addr >= 0x002000 && addr < 0x004000) ||
           (addr >= 0x400000 && addr < 0x402000 && addr != PGRAPH_INTR &&
            addr != PGRAPH_INTR_EN) ||
           (addr >= PRAMIN && addr < USER_BASE) ||
           (addr >= USER_BASE && addr < USER_END &&
            (addr & 0xffff) == USER_DMA_GET);
}

static int vga_port(hwaddr addr, bool *data)
{
    for (unsigned i = 0; i < ARRAY_SIZE(vga_ports); i++) {
        if (addr == vga_ports[i].index || addr == vga_ports[i].index + 1) {
            *data = addr != vga_ports[i].index;
            return vga_ports[i].bank;
        }
    }
    return -1;
}

static uint64_t nv18_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GNV18 *s = opaque;
    uint64_t ns = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
    uint64_t v;
    bool data;
    int bank = size == 1 ? vga_port(addr, &data) : -1;
    uint8_t b;
    uint32_t w;

    if (addr >= PME_BASE && addr < PME_END &&
        nv18_video_read(s->video, addr, &w)) {
        return w;
    }
    if (bank >= 2 && data &&
        mmi3g_nv18_i2c_read(s->i2c, s->vga_index[bank], &b)) {
        return b;
    }
    if (bank >= 0) {
        v = data ? s->vga[bank][s->vga_index[bank]] : s->vga_index[bank];
        if (data) {
            qemu_log_mask(LOG_UNIMP, "nv18: vga%d[0x%02x] -> 0x%02" PRIx64
                          "\n", bank, s->vga_index[bank], v);
        }
        return v;
    }
    if (addr >= USER_BASE && addr < USER_END && (addr & 0xffff) == USER_REF) {
        return qatomic_read(&s->ch[(addr - USER_BASE) >> 16].ref);
    }
    if (addr < USER_BASE && addr != PFIFO_CACHE_ERROR && engine_reg(addr)) {
        gpu_drain(s);
    }
    if (addr == PMC_INTR_0 || addr == PCRTC_INTR(0) ||
        addr == PCRTC_INTR(1)) {
        vblank_sync(s);
    }
    switch (addr) {
    case PFB_CSTATUS:
        return FB_SIZE;
    case PMC_INTR_0:
        return pmc_intr(s);
    case PGRAPH_INTR:
        return qatomic_load_acquire(&s->pgraph_intr);
    case PCRTC_INTR(0):
        return s->crtc_intr[0];
    case PCRTC_INTR(1):
        return s->crtc_intr[1];
    case PCRTC_RASTER(0):
    case PCRTC_RASTER(1):
        v = raster_line();
        return v | (v >= ACTIVE_LINES ? 1u << 16 : 0);
    case VGA_STATUS(0):
    case VGA_STATUS(1):
        return raster_line() >= ACTIVE_LINES ? 0x09 : 0x00;
    case PMC_BOOT_0:
        return NV18_BOOT_0;
    case PTIMER_TIME_0:
        return ns & 0xffffffe0;
    case PTIMER_TIME_1:
        return ns >> 32;
    case PFIFO_CACHE1_STATUS:
        return (ldl_le_p(s->store + addr) & ~0x111u) | 0x10;
    case PFIFO_CACHE1_DMA_PUSH:
        return (ldl_le_p(s->store + addr) & ~0x10u) | 0x100;
    case PFIFO_CACHE1_DMA_CTL:
        return ldl_le_p(s->store + addr) | 1u << 31;
    }
    v = ldn_le_p(s->store + addr, size);
    qemu_log_mask(LOG_UNIMP, "nv18: read 0x%06" HWADDR_PRIx "/%u -> 0x%"
                  PRIx64 "\n", addr, size, v);
    return v;
}

static void nv18_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GNV18 *s = opaque;
    bool data;
    int bank = size == 1 ? vga_port(addr, &data) : -1;

    if (bank >= 2 && data &&
        mmi3g_nv18_i2c_write(s->i2c, s->vga_index[bank], val)) {
        return;
    }
    if (bank >= 0) {
        if (data) {
            qemu_log_mask(LOG_UNIMP, "nv18: vga%d[0x%02x] = 0x%02" PRIx64
                          "\n", bank, s->vga_index[bank], val);
            s->vga[bank][s->vga_index[bank]] = val;
        } else {
            s->vga_index[bank] = val;
        }
        return;
    }

    qemu_log_mask(LOG_UNIMP, "nv18: write 0x%06" HWADDR_PRIx "/%u = 0x%"
                  PRIx64 "\n", addr, size, val);
    if (addr >= PME_BASE && addr < PME_END &&
        nv18_video_write(s->video, addr, val)) {
        return;
    }
    if (addr == PGRAPH_INTR) {
        qatomic_and(&s->pgraph_intr, ~val);
        nv18_update_irq(s);
        return;
    }
    if (addr == PCRTC_INTR(0) || addr == PCRTC_INTR(1) ||
        addr == PCRTC_INTR_EN(0) || addr == PCRTC_INTR_EN(1)) {
        vblank_sync(s);
    }
    if (addr == PCRTC_INTR(0) || addr == PCRTC_INTR(1)) {
        s->crtc_intr[addr == PCRTC_INTR(1)] &= ~val;
        nv18_update_irq(s);
        return;
    }
    if (engine_reg(addr)) {
        gpu_drain(s);
    }
    stn_le_p(s->store + addr, size, val);
    if (addr == PMC_INTR_EN_0 || addr == PGRAPH_INTR_EN ||
        addr == PCRTC_INTR_EN(0) || addr == PCRTC_INTR_EN(1)) {
        nv18_update_irq(s);
    }
    if (addr == PCRTC_INTR_EN(0) || addr == PCRTC_INTR_EN(1)) {
        vblank_arm(s);
    }
    if (addr >= USER_BASE && addr < USER_END &&
        (addr & 0xffff) == USER_DMA_PUT) {
        unsigned chid = (addr - USER_BASE) >> 16;

        s->ch[chid].put = val;
        fifo_kick(s, chid);
    } else if (addr >= USER_BASE && addr < USER_END &&
               (addr & 0xffff) == USER_DMA_GET) {
        s->ch[(addr - USER_BASE) >> 16].get = val;
        s->ch[(addr - USER_BASE) >> 16].count = 0;
    } else if (addr >= PRAMIN + RAMFC &&
               addr < PRAMIN + RAMFC + NR_CHANNELS * RAMFC_SIZE &&
               (addr & (RAMFC_SIZE - 1)) <= 4) {
        Channel *c = &s->ch[(addr - PRAMIN - RAMFC) / RAMFC_SIZE];

        if (addr & 4) {
            c->get = val;
            c->count = 0;
        } else {
            c->put = val;
        }
    } else if (addr == PGRAPH_FIFO && (val & 1)) {
        for (unsigned chid = 0; chid < NR_CHANNELS; chid++) {
            fifo_kick(s, chid);
        }
    }
}

static const MemoryRegionOps nv18_ops = {
    .read = nv18_read,
    .write = nv18_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static void nv18_irq_bh(void *opaque)
{
    nv18_update_irq(opaque);
}

static void nv18_reset(DeviceState *d)
{
    gpu_drain(MMI3G_NV18(d));
}

static const Property nv18_props[] = {
    DEFINE_PROP_BOOL("async", MMI3GNV18, async, true),
};

static void nv18_realize(PCIDevice *d, Error **errp)
{
    MMI3GNV18 *s = MMI3G_NV18(d);

    pci_set_byte(d->config + PCI_INTERRUPT_PIN, 1);
    pci_set_byte(d->config + PCI_MIN_GNT, 5);
    pci_set_byte(d->config + PCI_MAX_LAT, 1);
    s->store = g_malloc0(REGS_SIZE);
    s->i2c = mmi3g_nv18_i2c_init(DEVICE(d));
    s->video = nv18_video_new(s, DEVICE(i2c_slave_create_simple(
        mmi3g_nv18_i2c_bus(s->i2c, 2), TYPE_ADV7180, 0x20)));
    s->vblank = timer_new_ns(QEMU_CLOCK_VIRTUAL, nv18_vblank, s);
    memory_region_init_io(&s->regs, OBJECT(s), &nv18_ops, s, "nv18-regs",
                          REGS_SIZE);
    memory_region_init_ram(&s->vram, OBJECT(s), "nv18-vram", VRAM_SIZE,
                           &error_fatal);
    pci_register_bar(d, 0, PCI_BASE_ADDRESS_SPACE_MEMORY, &s->regs);
    pci_register_bar(d, 1, PCI_BASE_ADDRESS_SPACE_MEMORY |
                     PCI_BASE_ADDRESS_MEM_PREFETCH, &s->vram);
    s->gr = nv18_gr_new(s);
    s->disp = nv18_disp_new(s, DEVICE(d));
    if (s->async) {
        s->irq_bh = qemu_bh_new(nv18_irq_bh, s);
        qemu_mutex_init(&s->lock);
        qemu_cond_init(&s->work);
        qemu_cond_init(&s->done);
        qemu_thread_create(&s->thread, "nv18", gpu_thread, s,
                           QEMU_THREAD_DETACHED);
    }
}

static void nv18_class_init(ObjectClass *klass, const void *data)
{
    PCIDeviceClass *k = PCI_DEVICE_CLASS(klass);

    k->realize = nv18_realize;
    k->vendor_id = 0x10de;
    k->device_id = 0x0187;
    k->revision = 0xa2;
    k->class_id = PCI_CLASS_DISPLAY_VGA;
    device_class_set_props(DEVICE_CLASS(klass), nv18_props);
    device_class_set_legacy_reset(DEVICE_CLASS(klass), nv18_reset);
}

static const TypeInfo nv18_types[] = {
    {
        .name           = TYPE_MMI3G_NV18,
        .parent         = TYPE_PCI_DEVICE,
        .instance_size  = sizeof(MMI3GNV18),
        .class_init     = nv18_class_init,
        .interfaces = (const InterfaceInfo[]) {
            { INTERFACE_CONVENTIONAL_PCI_DEVICE },
            { },
        },
    },
};

DEFINE_TYPES(nv18_types)
