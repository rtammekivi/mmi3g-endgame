/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "ui/console.h"
#include "hw/sh4/mmi3g_nv18.h"

#define PCRTC_START 0x600800

typedef struct {
    unsigned width, height, stride, bpp;
    uint32_t start;
    pixman_format_code_t format;
} NV18Mode;

struct NV18Disp {
    MMI3GNV18 *nv;
    QemuConsole *con;
    NV18Mode mode;
};

static bool disp_mode(NV18Disp *d, NV18Mode *m)
{
    MMI3GNV18 *s = d->nv;
    uint8_t cr07 = nv18_crtc(s, 0, 0x07);

    memset(m, 0, sizeof(*m));
    switch (nv18_crtc(s, 0, 0x28) & 3) {
    case 2:
        m->format = PIXMAN_r5g6b5;
        m->bpp = 2;
        break;
    case 3:
        m->format = PIXMAN_LE_x8r8g8b8;
        m->bpp = 4;
        break;
    default:
        return false;
    }
    m->width = (nv18_crtc(s, 0, 0x01) + 1 +
                ((nv18_crtc(s, 0, 0x2d) & 0x02) << 7)) * 8;
    m->height = (nv18_crtc(s, 0, 0x12) | (cr07 & 0x02) << 7 |
                 (cr07 & 0x40) << 3 |
                 (nv18_crtc(s, 0, 0x25) & 0x02) << 9) + 1;
    m->stride = (nv18_crtc(s, 0, 0x13) |
                 (nv18_crtc(s, 0, 0x19) & 0xe0) << 3 |
                 (nv18_crtc(s, 0, 0x42) & 0x40) << 5) * 8;
    m->start = nv18_reg(s, PCRTC_START) & ~3u;
    return m->width >= 64 && m->height >= 64 &&
           m->stride >= m->width * m->bpp &&
           (uint64_t)m->start + (uint64_t)m->stride * m->height <=
           memory_region_size(nv18_vram(s));
}

static bool disp_update(void *opaque)
{
    NV18Disp *d = opaque;
    MemoryRegion *vram = nv18_vram(d->nv);
    DirtyBitmapSnapshot *snap;
    NV18Mode m;
    int ys = -1;
    unsigned y;

    if (!disp_mode(d, &m)) {
        return true;
    }
    if (memcmp(&d->mode, &m, sizeof(m))) {
        d->mode = m;
        qemu_console_set_surface(d->con, qemu_create_displaysurface_from(
            m.width, m.height, m.format, m.stride,
            (uint8_t *)memory_region_get_ram_ptr(vram) + m.start));
        memory_region_snapshot_and_clear_dirty(vram, m.start,
                                               m.stride * m.height,
                                               DIRTY_MEMORY_VGA);
        qemu_console_update_full(d->con);
        return true;
    }
    snap = memory_region_snapshot_and_clear_dirty(vram, m.start,
                                                  m.stride * m.height,
                                                  DIRTY_MEMORY_VGA);
    for (y = 0; y < m.height; y++) {
        bool dirty = memory_region_snapshot_get_dirty(vram, snap,
                                                      m.start + m.stride * y,
                                                      m.stride);

        if (dirty && ys < 0) {
            ys = y;
        } else if (!dirty && ys >= 0) {
            qemu_console_update(d->con, 0, ys, m.width, y - ys);
            ys = -1;
        }
    }
    if (ys >= 0) {
        qemu_console_update(d->con, 0, ys, m.width, y - ys);
    }
    g_free(snap);
    return true;
}

static void disp_invalidate(void *opaque)
{
    NV18Disp *d = opaque;

    memset(&d->mode, 0, sizeof(d->mode));
}

static const GraphicHwOps disp_ops = {
    .invalidate = disp_invalidate,
    .gfx_update = disp_update,
};

NV18Disp *nv18_disp_new(MMI3GNV18 *s, DeviceState *dev)
{
    NV18Disp *d = g_new0(NV18Disp, 1);

    d->nv = s;
    d->con = qemu_graphic_console_create(dev, 0, &disp_ops, d);
    memory_region_set_log(nv18_vram(s), true, DIRTY_MEMORY_VGA);
    return d;
}
