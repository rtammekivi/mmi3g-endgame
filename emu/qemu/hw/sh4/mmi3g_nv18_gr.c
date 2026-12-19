/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "hw/pci/pci_device.h"
#include "hw/sh4/mmi3g_nv18.h"

#define CLASS_SURF2D_NV04 0x042
#define CLASS_SURF2D_NV10 0x062
#define CLASS_GDI 0x04a
#define CLASS_BLIT_NV04 0x05f
#define CLASS_BLIT_NV15 0x09f
#define CLASS_CELSIUS_NV10 0x056
#define CLASS_CELSIUS_NV15 0x096
#define CLASS_CELSIUS_NV17 0x099

#define PRIM_QUADS 8
#define MAX_VERTS 64

typedef struct {
    int x, y;
    uint32_t color, tex;
} Vertex;

typedef struct {
    uint32_t sem_dma, sem_off;

    uint32_t s2d_dma[2], s2d_format, s2d_pitch[2], s2d_off[2];
    uint32_t gdi_color, gdi_point;
    uint32_t blit_in, blit_out;

    uint32_t dma_tex[2], dma_color;
    uint32_t rt_horiz, rt_vert, rt_format, rt_pitch, color_off;
    uint32_t tex_off[2], tex_format[2], tex_enable[2], tex_pitch[2];
    uint32_t tex_size[2];
    uint32_t blend_enable, blend_src, blend_dst;
    uint32_t prim, color, tex0;
    float fx, fy;
    int ix, iy;
    unsigned nvert;
    Vertex v[MAX_VERTS];
} GrCtx;

struct NV18Gr {
    MMI3GNV18 *nv;
    GrCtx ctx[NV18_NR_CHANNELS];
};

typedef struct {
    uint8_t *base;
    uint64_t vram_off;
    uint32_t pitch, bpp, len;
} Surface;

static bool surface(NV18Gr *g, uint32_t dma, uint32_t off, uint32_t pitch,
                    uint32_t bpp, uint32_t rows, Surface *sf)
{
    MemoryRegion *vram = nv18_vram(g->nv);
    uint64_t addr;
    bool in_vram;

    if (!dma || !pitch || !nv18_dma_addr(g->nv, dma, off, &addr, &in_vram)) {
        return false;
    }
    if (!in_vram) {
        qemu_log_mask(LOG_UNIMP, "nv18: gr surface in system memory "
                      "(dma 0x%x off 0x%x)\n", dma, off);
        return false;
    }
    sf->base = (uint8_t *)memory_region_get_ram_ptr(vram) + addr;
    sf->vram_off = addr;
    sf->pitch = pitch;
    sf->bpp = bpp;
    sf->len = MIN((uint64_t)pitch * rows, memory_region_size(vram) - addr);
    return addr < memory_region_size(vram);
}

static bool surface_has(Surface *sf, int x, int y, int w)
{
    return x >= 0 && y >= 0 &&
           (uint64_t)y * sf->pitch + (uint64_t)(x + w) * sf->bpp <= sf->len;
}

static void surface_dirty(NV18Gr *g, Surface *sf, int y0, int y1)
{
    uint64_t start = sf->vram_off + (uint64_t)y0 * sf->pitch;
    uint64_t len = MIN((uint64_t)(y1 - y0) * sf->pitch, sf->len);

    if (y1 > y0) {
        memory_region_set_dirty(nv18_vram(g->nv), start, len);
    }
}

static unsigned s2d_bpp(uint32_t format)
{
    switch (format) {
    case 1:
        return 1;
    case 2 ... 5:
        return 2;
    case 6 ... 0xb:
        return 4;
    }
    return 0;
}

static bool s2d_surface(NV18Gr *g, GrCtx *c, unsigned i, unsigned rows,
                        Surface *sf)
{
    unsigned bpp = s2d_bpp(c->s2d_format);

    return bpp && surface(g, c->s2d_dma[i], c->s2d_off[i], c->s2d_pitch[i],
                          bpp, rows, sf);
}

static void put_px(uint8_t *p, unsigned bpp, uint32_t v)
{
    switch (bpp) {
    case 1:
        *p = v;
        break;
    case 2:
        stw_le_p(p, v);
        break;
    default:
        stl_le_p(p, v);
        break;
    }
}

static void gdi_fill(NV18Gr *g, GrCtx *c, uint32_t size)
{
    int x = c->gdi_point >> 16, y = c->gdi_point & 0xffff;
    int w = size >> 16, h = size & 0xffff;
    Surface sf;

    if (!w || !h || !s2d_surface(g, c, 1, y + h, &sf)) {
        return;
    }
    for (int j = y; j < y + h; j++) {
        if (!surface_has(&sf, x, j, w)) {
            h = j - y;
            break;
        }
        for (int i = x; i < x + w; i++) {
            put_px(sf.base + j * sf.pitch + i * sf.bpp, sf.bpp, c->gdi_color);
        }
    }
    surface_dirty(g, &sf, y, y + h);
}

static void image_blit(NV18Gr *g, GrCtx *c, uint32_t size)
{
    int sx = c->blit_in & 0xffff, sy = c->blit_in >> 16;
    int dx = c->blit_out & 0xffff, dy = c->blit_out >> 16;
    int w = size & 0xffff, h = size >> 16;
    Surface src, dst;

    if (!w || !h || !s2d_surface(g, c, 0, sy + h, &src) ||
        !s2d_surface(g, c, 1, dy + h, &dst) ||
        !surface_has(&src, sx, sy + h - 1, w) ||
        !surface_has(&dst, dx, dy + h - 1, w)) {
        return;
    }
    for (int k = 0; k < h; k++) {
        int j = (src.base + sy * src.pitch < dst.base + dy * dst.pitch) ?
                h - 1 - k : k;

        memmove(dst.base + (dy + j) * dst.pitch + dx * dst.bpp,
                src.base + (sy + j) * src.pitch + sx * src.bpp,
                w * dst.bpp);
    }
    surface_dirty(g, &dst, dy, dy + h);
}

static uint32_t expand(uint32_t v, unsigned shift, unsigned bits)
{
    uint32_t x = (v >> shift) & ((1u << bits) - 1);

    return (x << (8 - bits)) | (x >> (2 * bits - 8));
}

static uint32_t argb(uint32_t a, uint32_t r, uint32_t gr, uint32_t b)
{
    return a << 24 | r << 16 | gr << 8 | b;
}

static bool tex_texel(NV18Gr *g, GrCtx *c, int s, int t, uint32_t *out)
{
    uint32_t fmt = c->tex_format[0];
    uint32_t w = c->tex_size[0] >> 16, h = c->tex_size[0] & 0xffff;
    uint32_t pitch = c->tex_pitch[0] >> 16;
    uint32_t dma = (fmt & 1) ? c->dma_tex[0] : c->dma_tex[1];
    unsigned bpp;
    Surface sf;
    uint8_t *p;
    uint32_t v;

    switch (fmt & 0xf80) {
    case 0x300:
    case 0x380:
    case 0x900:
        bpp = 4;
        break;
    case 0x100:
    case 0x200:
    case 0x280:
    case 0x800:
    case 0x880:
        bpp = 2;
        break;
    default:
        return false;
    }
    s = MAX(0, MIN(s, (int)w - 1));
    t = MAX(0, MIN(t, (int)h - 1));
    if (!surface(g, dma, c->tex_off[0], pitch, bpp, h, &sf) ||
        !surface_has(&sf, s, t, 1)) {
        return false;
    }
    p = sf.base + t * pitch + s * bpp;
    v = bpp == 4 ? ldl_le_p(p) : lduw_le_p(p);
    switch (fmt & 0xf80) {
    case 0x380:
        v |= 0xff000000;
        break;
    case 0x100:
    case 0x800:
        v = argb((v & 0x8000) ? 0xff : 0, expand(v, 10, 5), expand(v, 5, 5),
                 expand(v, 0, 5));
        break;
    case 0x200:
        v = argb(expand(v, 12, 4), expand(v, 8, 4), expand(v, 4, 4),
                 expand(v, 0, 4));
        break;
    case 0x280:
    case 0x880:
        v = argb(0xff, expand(v, 11, 5), expand(v, 5, 6), expand(v, 0, 5));
        break;
    }
    *out = v;
    return true;
}

static uint32_t modulate(uint32_t a, uint32_t b)
{
    uint32_t r = 0;

    for (int i = 0; i < 32; i += 8) {
        r |= (((a >> i) & 0xff) * ((b >> i) & 0xff) + 127) / 255 << i;
    }
    return r;
}

static uint32_t blend_factor(uint32_t f, uint32_t src, uint32_t dst)
{
    uint32_t sa = src >> 24, da = dst >> 24;

    switch (f) {
    case 0:
        return 0;
    case 1:
        return 255;
    case 0x302:
        return sa;
    case 0x303:
        return 255 - sa;
    case 0x304:
        return da;
    case 0x305:
        return 255 - da;
    }
    return 255;
}

static uint32_t blend(GrCtx *c, uint32_t src, uint32_t dst)
{
    uint32_t fs = blend_factor(c->blend_src, src, dst);
    uint32_t fd = blend_factor(c->blend_dst, src, dst);
    uint32_t r = 0;

    for (int i = 0; i < 32; i += 8) {
        uint32_t v = (((src >> i) & 0xff) * fs + ((dst >> i) & 0xff) * fd +
                      127) / 255;

        r |= MIN(v, 255u) << i;
    }
    return r;
}

static int lerp(int a, int b, int pos, int len)
{
    return len ? a + (int)((int64_t)(b - a) * pos / len) : a;
}

static void draw_quad(NV18Gr *g, GrCtx *c, const Vertex *q)
{
    const Vertex *lo = &q[0], *hi = &q[0];
    unsigned cfmt = c->rt_format & 0xf;
    unsigned bpp = cfmt == 3 ? 2 : 4;
    int rw = c->rt_horiz >> 16, rh = c->rt_vert >> 16;
    int x0, y0, x1, y1;
    bool tex = c->tex_enable[0] & 0x40000000;
    Surface sf;

    for (int i = 1; i < 4; i++) {
        if (q[i].x + q[i].y < lo->x + lo->y) {
            lo = &q[i];
        }
        if (q[i].x + q[i].y > hi->x + hi->y) {
            hi = &q[i];
        }
    }
    x0 = MAX(lo->x, 0);
    y0 = MAX(lo->y, 0);
    x1 = MIN(hi->x, rw);
    y1 = MIN(hi->y, rh);
    if (x0 >= x1 || y0 >= y1 ||
        !surface(g, c->dma_color, c->color_off, c->rt_pitch & 0xffff, bpp,
                 y1, &sf)) {
        return;
    }
    for (int y = y0; y < y1; y++) {
        int t = lerp(lo->tex >> 16, hi->tex >> 16, y - lo->y, hi->y - lo->y);

        if (!surface_has(&sf, x0, y, x1 - x0)) {
            y1 = y;
            break;
        }
        for (int x = x0; x < x1; x++) {
            uint8_t *p = sf.base + y * sf.pitch + x * bpp;
            uint32_t px = lo->color, texel;

            if (tex && tex_texel(g, c, lerp(lo->tex & 0xffff,
                                            hi->tex & 0xffff, x - lo->x,
                                            hi->x - lo->x), t, &texel)) {
                px = modulate(texel, lo->color);
            }
            if (c->blend_enable & 1) {
                uint32_t d = bpp == 4 ? ldl_le_p(p) :
                    argb(0xff, expand(lduw_le_p(p), 11, 5),
                         expand(lduw_le_p(p), 5, 6),
                         expand(lduw_le_p(p), 0, 5));

                px = blend(c, px, d);
            }
            if (bpp == 2) {
                stw_le_p(p, ((px >> 8) & 0xf800) | ((px >> 5) & 0x7e0) |
                         ((px >> 3) & 0x1f));
            } else {
                stl_le_p(p, cfmt == 5 ? px | 0xff000000 : px);
            }
        }
    }
    surface_dirty(g, &sf, y0, y1);
}

static void emit_vertex(GrCtx *c, int x, int y)
{
    if (c->nvert < MAX_VERTS) {
        c->v[c->nvert++] = (Vertex){ x, y, c->color, c->tex0 };
    }
}

static void end_prim(NV18Gr *g, GrCtx *c)
{
    if (c->prim == PRIM_QUADS) {
        for (unsigned i = 0; i + 4 <= c->nvert; i += 4) {
            draw_quad(g, c, &c->v[i]);
        }
    } else if (c->prim && c->nvert) {
        qemu_log_mask(LOG_UNIMP, "nv18: celsius primitive %u with %u "
                      "vertices not drawn\n", c->prim, c->nvert);
    }
    c->nvert = 0;
}

static uint32_t col4i(uint32_t v)
{
    return argb(v >> 24, v & 0xff, (v >> 8) & 0xff, (v >> 16) & 0xff);
}

static void celsius_method(NV18Gr *g, unsigned chid, GrCtx *c,
                           uint32_t mthd, uint32_t val)
{
    switch (mthd) {
    case 0x0184:
    case 0x0188:
        c->dma_tex[(mthd - 0x184) / 4] = nv18_obj_inst(g->nv, chid, val);
        break;
    case 0x0194:
        c->dma_color = nv18_obj_inst(g->nv, chid, val);
        break;
    case 0x0200:
        c->rt_horiz = val;
        break;
    case 0x0204:
        c->rt_vert = val;
        break;
    case 0x0208:
        c->rt_format = val;
        break;
    case 0x020c:
        c->rt_pitch = val;
        break;
    case 0x0210:
        c->color_off = val;
        break;
    case 0x0218:
    case 0x021c:
        c->tex_off[(mthd - 0x218) / 4] = val;
        break;
    case 0x0220:
    case 0x0224:
        c->tex_format[(mthd - 0x220) / 4] = val;
        break;
    case 0x0228:
    case 0x022c:
        c->tex_enable[(mthd - 0x228) / 4] = val;
        break;
    case 0x0230:
    case 0x0234:
        c->tex_pitch[(mthd - 0x230) / 4] = val;
        break;
    case 0x0240:
    case 0x0244:
        c->tex_size[(mthd - 0x240) / 4] = val;
        break;
    case 0x0304:
        c->blend_enable = val;
        break;
    case 0x0344:
        c->blend_src = val;
        break;
    case 0x0348:
        c->blend_dst = val;
        break;
    case 0x0c00:
        c->fx = *(float *)&val;
        break;
    case 0x0c04:
        c->fy = *(float *)&val;
        break;
    case 0x0c08:
    case 0x0c24:
        emit_vertex(c, (int)c->fx, (int)c->fy);
        break;
    case 0x0c18:
        c->fx = *(float *)&val;
        break;
    case 0x0c1c:
        c->fy = *(float *)&val;
        break;
    case 0x0c28:
        c->ix = (int16_t)val;
        c->iy = (int16_t)(val >> 16);
        break;
    case 0x0c2c:
        emit_vertex(c, c->ix, c->iy);
        break;
    case 0x0c6c:
        c->color = col4i(val);
        break;
    case 0x0c98:
        c->tex0 = val;
        break;
    case 0x0dfc:
        if (val) {
            c->prim = val;
            c->nvert = 0;
        } else {
            end_prim(g, c);
            c->prim = 0;
        }
        break;
    }
}

static void semaphore(NV18Gr *g, GrCtx *c, uint32_t mthd, uint32_t val)
{
    uint64_t addr;
    bool vram;
    uint8_t b[4];

    if (!c->sem_dma || !nv18_dma_addr(g->nv, c->sem_dma, c->sem_off, &addr,
                                      &vram)) {
        return;
    }
    if (mthd == 0x6c) {
        stl_le_p(b, val);
        if (!vram) {
            pci_dma_write(PCI_DEVICE(g->nv), addr, b, 4);
        } else if (addr + 4 <= memory_region_size(nv18_vram(g->nv))) {
            memcpy((uint8_t *)memory_region_get_ram_ptr(nv18_vram(g->nv)) +
                   addr, b, 4);
        }
        return;
    }
    if (vram) {
        memcpy(b, (uint8_t *)memory_region_get_ram_ptr(nv18_vram(g->nv)) +
               MIN(addr, memory_region_size(nv18_vram(g->nv)) - 4), 4);
    } else {
        pci_dma_read(PCI_DEVICE(g->nv), addr, b, 4);
    }
    if (ldl_le_p(b) != val) {
        qemu_log_mask(LOG_UNIMP, "nv18: semaphore acquire 0x%x at 0x%x "
                      "reads 0x%x\n", val, c->sem_off, ldl_le_p(b));
    }
}

void nv18_gr_method(NV18Gr *g, unsigned chid, uint32_t class,
                    uint32_t mthd, uint32_t val)
{
    GrCtx *c = &g->ctx[chid];

    switch (mthd) {
    case 0x60:
        c->sem_dma = nv18_obj_inst(g->nv, chid, val);
        return;
    case 0x64:
        c->sem_off = val;
        return;
    case 0x68:
    case 0x6c:
        semaphore(g, c, mthd, val);
        return;
    }
    switch (class) {
    case CLASS_SURF2D_NV04:
    case CLASS_SURF2D_NV10:
        switch (mthd) {
        case 0x184:
        case 0x188:
            c->s2d_dma[(mthd - 0x184) / 4] = nv18_obj_inst(g->nv, chid, val);
            break;
        case 0x300:
            c->s2d_format = val;
            break;
        case 0x304:
            c->s2d_pitch[0] = val & 0xffff;
            c->s2d_pitch[1] = val >> 16;
            break;
        case 0x308:
        case 0x30c:
            c->s2d_off[(mthd - 0x308) / 4] = val;
            break;
        }
        break;
    case CLASS_GDI:
        if (mthd == 0x3fc) {
            c->gdi_color = val;
        } else if (mthd >= 0x400 && mthd < 0x600) {
            if (mthd & 4) {
                gdi_fill(g, c, val);
            } else {
                c->gdi_point = val;
            }
        }
        break;
    case CLASS_BLIT_NV04:
    case CLASS_BLIT_NV15:
        if (mthd == 0x300) {
            c->blit_in = val;
        } else if (mthd == 0x304) {
            c->blit_out = val;
        } else if (mthd == 0x308) {
            image_blit(g, c, val);
        }
        break;
    case CLASS_CELSIUS_NV10:
    case CLASS_CELSIUS_NV15:
    case CLASS_CELSIUS_NV17:
        celsius_method(g, chid, c, mthd, val);
        break;
    }
}

NV18Gr *nv18_gr_new(MMI3GNV18 *s)
{
    NV18Gr *g = g_new0(NV18Gr, 1);

    g->nv = s;
    return g;
}
