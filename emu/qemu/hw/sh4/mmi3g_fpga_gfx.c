/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qapi/error.h"
#include "hw/core/irq.h"
#include "system/memory.h"
#include "ui/console.h"
#include "hw/sh4/mmi3g.h"

#define GFX_BASE 0x08000000
#define GFX_SIZE 0x04000000
#define VRAM_BASE 0x0c000000
#define VRAM_SIZE (8 * 1024 * 1024)
#define IRQ_REGS 0x800000
#define PNP_REG 0xe00000
#define QUEUE_REGS 0x200000
#define QUEUE_FIFO 0x300000
#define QUEUE_FREE 0x200
#define DC_REGS 0x40
#define DC_LAYERS 0x08
#define DC_L2_ALPHA 0x0c
#define DC_L2_BLEND 0x04
#define DC_L2_SURFACE 0x18
#define DC_L0_SURFACE 0x20
#define WIDTH 400
#define HEIGHT 240
#define FRAME_NS (NANOSECONDS_PER_SECOND / 60)

#define IRQ_VSYNC 1
#define IRQ_ENGINE 8

#define CMD_REGS 0x80000000u
#define CMD_EXEC 0x01000000u
#define CMD_IRQ 0x40000000u

#define BLT_REGS 0x20
#define BLT_SRC 0x10
#define BLT_SRC_ALPHA 0x11
#define BLT_DST 0x12
#define BLT_DST_ALPHA 0x13
#define BLT_SRC_STRIDE 0x14
#define BLT_DST_STRIDE 0x15
#define BLT_SRC_POS 0x16
#define BLT_DST_POS 0x17
#define BLT_SIZE 0x18
#define BLT_COLOR 0x19
#define BLT_FACTOR_REG 0x1b
#define BLT_LANES 0x600
#define BLT_RGB 0x200
#define BLT_ALPHA 0x400
#define BLT_FACTOR 0x10
#define BLT_SRC_COLOR 0x1
#define BLT_GLOBAL 0x2
#define BLT_ALPHA_MAP 0x208

#define PNP_BLITTER 0x20

struct MMI3GFpgaGfx {
    MemoryRegion regs, vram;
    qemu_irq irq;
    QEMUTimer *vsync;
    QemuConsole *con;
    uint32_t pnp_index, mask, enable, status;
    uint32_t dc[DC_REGS];
    unsigned cmd_words, cmd_reg;
    uint32_t blt[BLT_REGS];
    GHashTable *store;
};

static void gfx_update(MMI3GFpgaGfx *g)
{
    qemu_set_irq(g->irq, (g->status & ~g->mask) != 0);
}

static void gfx_vsync_arm(MMI3GFpgaGfx *g)
{
    if (g->enable & IRQ_VSYNC) {
        int64_t now = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);

        timer_mod(g->vsync, (now / FRAME_NS + 1) * FRAME_NS);
    } else {
        timer_del(g->vsync);
    }
}

static void gfx_vsync(void *opaque)
{
    MMI3GFpgaGfx *g = opaque;

    g->status |= IRQ_VSYNC;
    gfx_update(g);
    gfx_vsync_arm(g);
}

static uint32_t gfx_pnp(MMI3GFpgaGfx *g)
{
    switch (g->pnp_index) {
    case 0:
        return 0x6c;
    case 1:
        return 1;
    case 2:
        return 2;
    case 8:
        return PNP_BLITTER;
    case 9:
        return 3;
    case 0xe:
        return 9;
    }
    return 0;
}

static uint8_t *blt_ptr(MMI3GFpgaGfx *g, uint32_t base, uint32_t stride,
                        uint32_t pos, unsigned bpp, unsigned w, unsigned h)
{
    uint64_t off = (uint64_t)base + ((pos >> 16) & 0x7ff) * stride +
                   (pos & 0x7ff) * bpp;

    if (!w || !h || off + (uint64_t)(h - 1) * stride + w * bpp > VRAM_SIZE) {
        return NULL;
    }
    return (uint8_t *)memory_region_get_ram_ptr(&g->vram) + off;
}

static uint32_t blt_mix(uint32_t s, uint32_t d, unsigned a)
{
    uint32_t r = 0;

    for (unsigned sh = 0; sh < 32; sh += 8) {
        r |= (((s >> sh) & 0xff) * a + ((d >> sh) & 0xff) * (255 - a)) / 255
             << sh;
    }
    return r;
}

static uint32_t blt_lanes(uint32_t op, uint32_t s, uint32_t d)
{
    return (op & BLT_LANES) == BLT_RGB ? (s & 0xffffff) | (d & 0xff000000) : s;
}

static void gfx_blit(MMI3GFpgaGfx *g, uint32_t op)
{
    uint32_t *r = g->blt;
    unsigned w = r[BLT_SIZE] & 0x7ff, h = (r[BLT_SIZE] >> 16) & 0x7ff;
    bool fill = (op & 0xef) == 0xef, copy = !fill && (op & 0xe0) == 0xe0;
    bool plane = (fill || copy) && (op & BLT_LANES) == BLT_ALPHA;
    unsigned bpp = plane ? 1 : 4;
    unsigned dstride = r[BLT_DST_STRIDE] * bpp, sstride = r[BLT_SRC_STRIDE] * bpp;
    uint8_t *d = blt_ptr(g, r[plane ? BLT_DST_ALPHA : BLT_DST], dstride,
                         r[BLT_DST_POS], bpp, w, h);
    const uint8_t *src = NULL, *sa = NULL;
    g_autofree uint8_t *row = NULL;

    if (!d) {
        return;
    }
    if (copy || (!fill && !(op & BLT_SRC_COLOR))) {
        src = blt_ptr(g, r[plane ? BLT_SRC_ALPHA : BLT_SRC], sstride,
                      r[BLT_SRC_POS], bpp, w, h);
        if (!src) {
            return;
        }
    }
    if (!fill && !copy && (op & BLT_ALPHA_MAP) == BLT_ALPHA_MAP) {
        sa = blt_ptr(g, r[BLT_SRC_ALPHA], r[BLT_SRC_STRIDE], r[BLT_SRC_POS],
                     1, w, h);
    }
    row = g_malloc(w * bpp);
    for (unsigned y = 0; y < h; y++) {
        unsigned yy = copy && src < d ? h - 1 - y : y;
        uint8_t *dp = d + yy * dstride;

        if (copy) {
            memcpy(row, src + yy * sstride, w * bpp);
        }
        for (unsigned x = 0; x < w; x++) {
            uint32_t dv, s;
            unsigned a;

            if (plane) {
                dp[x] = fill ? r[BLT_COLOR] >> 24 : row[x];
                continue;
            }
            dv = ldl_le_p(dp + x * 4);
            if (fill || copy) {
                s = fill ? r[BLT_COLOR] : ldl_le_p(row + x * 4);
                stl_le_p(dp + x * 4, blt_lanes(op, s, dv));
                continue;
            }
            s = src ? ldl_le_p(src + yy * sstride + x * 4) : r[BLT_COLOR];
            a = s >> 24;
            if (sa) {
                a = sa[yy * r[BLT_SRC_STRIDE] + x];
            } else if (op & BLT_GLOBAL) {
                a = r[BLT_COLOR] >> 24;
            }
            if (op & BLT_FACTOR) {
                a = a * (r[BLT_FACTOR_REG] & 0xff) / 255;
            }
            stl_le_p(dp + x * 4, (blt_mix(s, dv, a) & 0xffffff) |
                     (a + (dv >> 24) * (255 - a) / 255) << 24);
        }
    }
}

static void gfx_queue(MMI3GFpgaGfx *g, uint32_t val)
{
    if (g->cmd_words) {
        g->cmd_words--;
        g->blt[g->cmd_reg++ & (BLT_REGS - 1)] = val;
    } else if ((val & CMD_REGS) && !(val & CMD_EXEC)) {
        g->cmd_words = MAX((val >> 16) & 0xff, 1) - 1;
        g->cmd_reg = val & 0xffff;
    } else if (val & CMD_REGS) {
        gfx_blit(g, val);
    } else if (val == CMD_IRQ) {
        g->status |= IRQ_ENGINE;
        gfx_update(g);
    } else {
        qemu_log_mask(LOG_UNIMP, "fpga-gfx: queue 0x%08x\n", val);
    }
}

static uint64_t gfx_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFpgaGfx *g = opaque;

    if (addr < DC_REGS * 4) {
        return g->dc[addr >> 2];
    }
    switch (addr) {
    case QUEUE_REGS + 8:
        return 0;
    case QUEUE_REGS + 0xc:
        return QUEUE_FREE;
    case PNP_REG:
        return gfx_pnp(g);
    case IRQ_REGS:
        return g->mask;
    case IRQ_REGS + 4:
        return g->enable;
    case IRQ_REGS + 8:
        return g->status;
    }
    qemu_log_mask(LOG_UNIMP, "fpga-gfx: read 0x%07" HWADDR_PRIx "/%u\n",
                  addr, size);
    return GPOINTER_TO_UINT(g_hash_table_lookup(g->store,
                                                GUINT_TO_POINTER(addr)));
}

static void gfx_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GFpgaGfx *g = opaque;

    if (addr < DC_REGS * 4) {
        g->dc[addr >> 2] = val;
        return;
    }
    switch (addr) {
    case QUEUE_FIFO:
        gfx_queue(g, val);
        return;
    case PNP_REG:
        g->pnp_index = val;
        return;
    case IRQ_REGS:
        g->mask = val;
        gfx_update(g);
        return;
    case IRQ_REGS + 4:
        g->enable = val;
        gfx_vsync_arm(g);
        return;
    case IRQ_REGS + 8:
        g->status &= ~val;
        gfx_update(g);
        return;
    }
    qemu_log_mask(LOG_UNIMP, "fpga-gfx: write 0x%07" HWADDR_PRIx "/%u = 0x%"
                  PRIx64 "\n", addr, size, val);
    g_hash_table_insert(g->store, GUINT_TO_POINTER(addr),
                        GUINT_TO_POINTER((uint32_t)val));
}

static const MemoryRegionOps gfx_ops = {
    .read = gfx_read,
    .write = gfx_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static const uint32_t *gfx_layer(MMI3GFpgaGfx *g, unsigned reg)
{
    uint32_t off = g->dc[reg >> 2];

    if (off > VRAM_SIZE - WIDTH * HEIGHT * 4 || (off & 3)) {
        return NULL;
    }
    return (const uint32_t *)((uint8_t *)memory_region_get_ram_ptr(&g->vram) +
                              off);
}

static bool gfx_display(void *opaque)
{
    MMI3GFpgaGfx *g = opaque;
    DisplaySurface *ds = qemu_console_surface(g->con);
    uint32_t layers = g->dc[DC_LAYERS >> 2];
    const uint32_t *l0 = layers & 2 ? gfx_layer(g, DC_L0_SURFACE) : NULL;
    const uint32_t *l2 = layers & 1 ? gfx_layer(g, DC_L2_SURFACE) : NULL;
    uint32_t *dst;

    if (!ds || surface_width(ds) != WIDTH || surface_height(ds) != HEIGHT) {
        qemu_console_resize(g->con, WIDTH, HEIGHT);
        ds = qemu_console_surface(g->con);
    }
    dst = surface_data(ds);
    for (unsigned i = 0; i < WIDTH * HEIGHT; i++) {
        uint32_t p = l0 ? l0[i] : 0;

        if (l2) {
            unsigned a = layers & DC_L2_BLEND ? l2[i] >> 24 : 0xff;

            p = blt_mix(l2[i], p, a * (g->dc[DC_L2_ALPHA >> 2] & 0xff) / 0xff);
        }
        dst[i] = p | 0xff000000;
    }
    qemu_console_update_full(g->con);
    return true;
}

static const GraphicHwOps gfx_hw_ops = {
    .gfx_update = gfx_display,
};

MMI3GFpgaGfx *mmi3g_fpga_gfx_init(Object *owner, MemoryRegion *bar,
                                  qemu_irq irq)
{
    MMI3GFpgaGfx *g = g_new0(MMI3GFpgaGfx, 1);

    g->irq = irq;
    g->store = g_hash_table_new(NULL, NULL);
    g->vsync = timer_new_ns(QEMU_CLOCK_VIRTUAL, gfx_vsync, g);
    memory_region_init_io(&g->regs, owner, &gfx_ops, g, "fpga-gfx", GFX_SIZE);
    memory_region_add_subregion(bar, GFX_BASE, &g->regs);
    memory_region_init_ram(&g->vram, owner, "fpga-vram", VRAM_SIZE,
                           &error_fatal);
    memory_region_add_subregion(bar, VRAM_BASE, &g->vram);
    g->con = qemu_graphic_console_create(DEVICE(owner), 0, &gfx_hw_ops, g);
    return g;
}

void mmi3g_fpga_gfx_reset(MMI3GFpgaGfx *g)
{
    timer_del(g->vsync);
    g->pnp_index = 0;
    g->mask = 0xffffffff;
    g->enable = 0;
    g->status = 0;
    g->cmd_words = 0;
    memset(g->blt, 0, sizeof(g->blt));
    memset(g->dc, 0, sizeof(g->dc));
    g_hash_table_remove_all(g->store);
    gfx_update(g);
}
