/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "mmi3g_nv18_gr.h"

unsigned pf_bpp(unsigned pf)
{
    switch (pf) {
    case PF_Y8:
    case PF_I8:
        return 1;
    case PF_Y16:
    case PF_X1R5G5B5:
    case PF_A1R5G5B5:
    case PF_A4R4G4B4:
    case PF_R5G6B5:
    case PF_YUY2:
    case PF_UYVY:
    case PF_G8B8:
    case PF_B8G8:
        return 2;
    case PF_Y32:
    case PF_X8R8G8B8:
    case PF_A8R8G8B8:
        return 4;
    }
    return 0;
}

static uint32_t expand(uint32_t v, unsigned shift, unsigned bits)
{
    uint32_t x = (v >> shift) & ((1u << bits) - 1);

    return bits == 1 ? x * 0xff : (x << (8 - bits)) | (x >> (2 * bits - 8));
}

static uint32_t argb(uint32_t a, uint32_t r, uint32_t gr, uint32_t b)
{
    return a << 24 | r << 16 | gr << 8 | b;
}

static uint32_t gray(uint32_t v)
{
    return argb(0xff, v, v, v);
}

uint32_t pf_load(unsigned pf, const uint8_t *p)
{
    uint32_t v;

    switch (pf) {
    case PF_Y8:
        return gray(*p);
    case PF_I8:
        return *p * 0x01010101u;
    case PF_Y16:
        return gray(p[1]);
    case PF_Y32:
    case PF_A8R8G8B8:
        return ldl_le_p(p);
    case PF_X8R8G8B8:
        return ldl_le_p(p) | 0xff000000;
    }
    v = lduw_le_p(p);
    switch (pf) {
    case PF_X1R5G5B5:
        return argb(0xff, expand(v, 10, 5), expand(v, 5, 5), expand(v, 0, 5));
    case PF_A1R5G5B5:
        return argb(expand(v, 15, 1), expand(v, 10, 5), expand(v, 5, 5),
                    expand(v, 0, 5));
    case PF_A4R4G4B4:
        return argb(expand(v, 12, 4), expand(v, 8, 4), expand(v, 4, 4),
                    expand(v, 0, 4));
    case PF_R5G6B5:
        return argb(0xff, expand(v, 11, 5), expand(v, 5, 6), expand(v, 0, 5));
    case PF_G8B8:
        return argb(0xff, 0, p[1], p[0]);
    case PF_B8G8:
        return argb(0xff, 0, p[0], p[1]);
    }
    return 0;
}

static uint32_t clamp8(int v)
{
    return MAX(0, MIN(v, 255));
}

uint32_t pf_load_yuv422(unsigned pf, const uint8_t *pair, bool odd)
{
    bool uyvy = pf == PF_UYVY;
    int y = pair[(uyvy ? 1 : 0) + 2 * odd] - 16;
    int cb = pair[uyvy ? 0 : 1] - 128, cr = pair[uyvy ? 2 : 3] - 128;

    return argb(0xff, clamp8((298 * y + 409 * cr + 128) >> 8),
                clamp8((298 * y - 100 * cb - 208 * cr + 128) >> 8),
                clamp8((298 * y + 516 * cb + 128) >> 8));
}

void pf_store(unsigned pf, uint8_t *p, uint32_t c)
{
    uint32_t a = c >> 24, r = (c >> 16) & 0xff, gr = (c >> 8) & 0xff;
    uint32_t b = c & 0xff;
    uint32_t y = (r * 77 + gr * 150 + b * 29) >> 8;

    switch (pf) {
    case PF_Y8:
        *p = y;
        break;
    case PF_I8:
        *p = a;
        break;
    case PF_Y16:
        stw_le_p(p, y << 8);
        break;
    case PF_Y32:
    case PF_A8R8G8B8:
        stl_le_p(p, c);
        break;
    case PF_X8R8G8B8:
        stl_le_p(p, c | 0xff000000);
        break;
    case PF_X1R5G5B5:
    case PF_A1R5G5B5:
        stw_le_p(p, (a >= 0x80 ? 0x8000 : 0) | (r >> 3) << 10 |
                 (gr >> 3) << 5 | b >> 3);
        break;
    case PF_A4R4G4B4:
        stw_le_p(p, (a >> 4) << 12 | (r >> 4) << 8 | (gr >> 4) << 4 | b >> 4);
        break;
    case PF_R5G6B5:
        stw_le_p(p, (r >> 3) << 11 | (gr >> 2) << 5 | b >> 3);
        break;
    case PF_G8B8:
        p[0] = b;
        p[1] = gr;
        break;
    }
}

unsigned surf2d_pf(uint32_t format)
{
    switch (format & 0xff) {
    case 1:
        return PF_Y8;
    case 2:
    case 3:
        return PF_X1R5G5B5;
    case 4:
        return PF_R5G6B5;
    case 5:
        return PF_Y16;
    case 6:
    case 7:
    case 8:
    case 9:
        return PF_X8R8G8B8;
    case 0xa:
        return PF_A8R8G8B8;
    case 0xb:
        return PF_Y32;
    }
    return PF_NONE;
}

bool gr_surface(NV18Gr *g, uint32_t dma, uint32_t off, unsigned pf,
                uint32_t pitch, Surface *sf)
{
    MemoryRegion *vram = nv18_vram(g->nv);
    uint64_t addr;
    bool in_vram;

    memset(sf, 0, sizeof(*sf));
    sf->bpp = pf_bpp(pf);
    if (!dma || !sf->bpp || !nv18_dma_addr(g->nv, dma, off, &addr, &in_vram)) {
        return false;
    }
    if (!in_vram) {
        qemu_log_mask(LOG_UNIMP, "nv18: gr surface in system memory "
                      "(dma 0x%x off 0x%x)\n", dma, off);
        return false;
    }
    if (addr >= memory_region_size(vram)) {
        return false;
    }
    sf->base = (uint8_t *)memory_region_get_ram_ptr(vram) + addr;
    sf->vram_off = addr;
    sf->pitch = pitch;
    sf->pf = pf;
    sf->len = memory_region_size(vram) - addr;
    sf->lo = UINT64_MAX;
    return true;
}

bool gr_swz_surface(NV18Gr *g, uint32_t dma, uint32_t off, unsigned pf,
                    unsigned log2w, unsigned log2h, Surface *sf)
{
    if (log2w > 11 || log2h > 11 ||
        !gr_surface(g, dma, off, pf, 0, sf)) {
        return false;
    }
    sf->swizzled = true;
    sf->log2w = log2w;
    sf->log2h = log2h;
    return true;
}

static uint64_t swizzle(unsigned x, unsigned y, unsigned lw, unsigned lh)
{
    uint64_t o = 0;
    unsigned bit = 0;

    for (unsigned i = 0; i < MAX(lw, lh); i++) {
        if (i < lw) {
            o |= (uint64_t)((x >> i) & 1) << bit++;
        }
        if (i < lh) {
            o |= (uint64_t)((y >> i) & 1) << bit++;
        }
    }
    return o;
}

static const uint32_t *swizzle_tab(unsigned lw, unsigned lh)
{
    static uint32_t *tab[12][12];
    uint32_t *t = tab[lw][lh];

    if (!t) {
        t = g_new(uint32_t, (1u << lw) + (1u << lh));
        for (unsigned x = 0; x < 1u << lw; x++) {
            t[x] = swizzle(x, 0, lw, lh);
        }
        for (unsigned y = 0; y < 1u << lh; y++) {
            t[(1u << lw) + y] = swizzle(0, y, lw, lh);
        }
        tab[lw][lh] = t;
    }
    return t;
}

uint8_t *gr_px(Surface *sf, int x, int y, bool write)
{
    uint64_t off;

    if (x < 0 || y < 0) {
        return NULL;
    }
    if (sf->swizzled) {
        if (x >= 1 << sf->log2w || y >= 1 << sf->log2h) {
            return NULL;
        }
        const uint32_t *t = swizzle_tab(sf->log2w, sf->log2h);

        off = (uint64_t)(t[x] | t[(1u << sf->log2w) + y]) * sf->bpp;
    } else {
        off = (uint64_t)y * sf->pitch + (uint64_t)x * sf->bpp;
    }
    if (off + sf->bpp > sf->len) {
        return NULL;
    }
    if (write) {
        sf->lo = MIN(sf->lo, off);
        sf->hi = MAX(sf->hi, off + sf->bpp);
    }
    return sf->base + off;
}

void gr_flush(NV18Gr *g, Surface *sf)
{
    if (sf->base && sf->hi > sf->lo) {
        memory_region_set_dirty(nv18_vram(g->nv), sf->vram_off + sf->lo,
                                sf->hi - sf->lo);
    }
    sf->lo = UINT64_MAX;
    sf->hi = 0;
}

bool gr_warn_once(GrCtx *c, unsigned bit)
{
    bool first = !(c->warned & (1u << bit));

    c->warned |= 1u << bit;
    return first;
}

static void semaphore(NV18Gr *g, GrCtx *c, uint32_t mthd, uint32_t val)
{
    uint8_t b[4];

    if (mthd == 0x6c) {
        stl_le_p(b, val);
        nv18_dma_rw(g->nv, c->sem_dma, c->sem_off, b, 4, true);
        return;
    }
    if (nv18_dma_rw(g->nv, c->sem_dma, c->sem_off, b, 4, false) &&
        ldl_le_p(b) != val) {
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
    if (mthd < 0x180) {
        return;
    }
    switch (class) {
    case CLASS_CELSIUS_NV10:
    case CLASS_CELSIUS_NV15:
    case CLASS_CELSIUS_NV17:
        nv18_celsius_method(g, chid, c, mthd, val);
        return;
    }
    if (!nv18_2d_method(g, chid, c, class, mthd, val)) {
        qemu_log_mask(LOG_UNIMP, "nv18: ch%u class 0x%03x method 0x%04x = "
                      "0x%08x not implemented\n", chid, class, mthd, val);
    }
}

NV18Gr *nv18_gr_new(MMI3GNV18 *s)
{
    NV18Gr *g = g_new0(NV18Gr, 1);

    g->nv = s;
    return g;
}
