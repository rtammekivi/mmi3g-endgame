/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include <math.h>
#include "mmi3g_nv18_gr.h"

enum {
    OP_SRCCOPY_AND,
    OP_ROP_AND,
    OP_BLEND_AND,
    OP_SRCCOPY,
    OP_SRCCOPY_PREMULT,
    OP_BLEND_PREMULT,
};

enum {
    WARN_ROP,
    WARN_SIFM_FORMAT,
    WARN_SIFM_FILTER,
    WARN_M2MF_INC,
    WARN_IFC_FORMAT,
    WARN_BLIT_OP,
};

static bool s2d_dst(NV18Gr *g, GrCtx *c, unsigned i, Surface *sf)
{
    return gr_surface(g, c->s2d_dma[i], c->s2d_off[i],
                      surf2d_pf(c->s2d_format), c->s2d_pitch[i], sf);
}

static bool bound_surface(NV18Gr *g, GrCtx *c, uint32_t surf, Surface *sf)
{
    switch (surf) {
    case CLASS_SWZSURF:
        return gr_swz_surface(g, c->swz_dma, c->swz_off,
                              surf2d_pf(c->swz_format),
                              (c->swz_format >> 16) & 0xff,
                              c->swz_format >> 24, sf);
    case CLASS_SURF2D_NV04:
    case CLASS_SURF2D_NV10:
        return s2d_dst(g, c, 1, sf);
    }
    return false;
}

static uint32_t bind_class(NV18Gr *g, unsigned chid, uint32_t handle)
{
    return nv18_inst_class(g->nv, nv18_obj_inst(g->nv, chid, handle));
}

static void put_raw(uint8_t *p, unsigned bpp, uint32_t v)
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

static uint32_t scale8(uint32_t v, uint32_t f)
{
    uint32_t r = 0;

    for (int i = 0; i < 32; i += 8) {
        r |= (((v >> i) & 0xff) * ((f >> i) & 0xff) + 127) / 255 << i;
    }
    return r;
}

static uint32_t lerp8(uint32_t s, uint32_t d, uint32_t a)
{
    uint32_t r = 0;

    for (int i = 0; i < 32; i += 8) {
        r |= ((((s >> i) & 0xff) * a + ((d >> i) & 0xff) * (255 - a) + 127) /
              255) << i;
    }
    return r;
}

static uint32_t add_sat8(uint32_t a, uint32_t b)
{
    uint32_t r = 0;

    for (int i = 0; i < 32; i += 8) {
        r |= MIN(((a >> i) & 0xff) + ((b >> i) & 0xff), 255u) << i;
    }
    return r;
}

static uint32_t apply_op(GrCtx *c, uint32_t op, uint32_t src, uint32_t dst)
{
    uint32_t s, a;

    switch (op) {
    case OP_SRCCOPY_PREMULT:
        return scale8(src, c->beta4);
    case OP_BLEND_PREMULT:
        s = scale8(src, c->beta4);
        a = 255 - (s >> 24);
        return add_sat8(s, scale8(dst, a * 0x01010101u));
    case OP_BLEND_AND:
        a = ((c->beta1 >> 23) & 0xff) * (src >> 24) / 255;
        return lerp8(src, dst, a);
    case OP_ROP_AND:
        if (gr_warn_once(c, WARN_ROP)) {
            qemu_log_mask(LOG_UNIMP, "nv18: 2d ROP_AND operation drawn as "
                          "SRCCOPY\n");
        }
        return src;
    }
    return src;
}

static bool op_needs_dst(uint32_t op)
{
    return op == OP_BLEND_PREMULT || op == OP_BLEND_AND;
}

static void put_px(GrCtx *c, Surface *sf, int x, int y, unsigned src_pf,
                   const uint8_t *src, uint32_t op)
{
    uint8_t *p = gr_px(sf, x, y, true);
    uint32_t d = 0;

    if (!p) {
        return;
    }
    if (src_pf == sf->pf && (op == OP_SRCCOPY || op == OP_SRCCOPY_AND)) {
        memcpy(p, src, sf->bpp);
        return;
    }
    if (op_needs_dst(op)) {
        d = pf_load(sf->pf, p);
    }
    pf_store(sf->pf, p, apply_op(c, op, pf_load(src_pf, src), d));
}

static unsigned gdi_pf(uint32_t format)
{
    switch (format) {
    case 1:
        return PF_R5G6B5;
    case 2:
        return PF_A1R5G5B5;
    }
    return PF_A8R8G8B8;
}

static void gdi_fill(GrCtx *c, Surface *sf, int x0, int y0, int x1, int y1,
                     unsigned src_pf, const uint8_t *src, bool raw)
{
    unsigned bpp = sf->bpp;
    uint8_t px[4];

    if (x0 >= x1 || y0 >= y1) {
        return;
    }
    if (raw) {
        put_raw(px, bpp, ldl_le_p(src));
    } else {
        pf_store(sf->pf, px, apply_op(c, c->gdi_op, pf_load(src_pf, src), 0));
    }
    for (int y = y0; y < y1; y++) {
        uint64_t row = (uint64_t)y * sf->pitch;
        uint64_t n;
        uint8_t *p;

        if (row + (uint64_t)x0 * bpp + bpp > sf->len) {
            continue;
        }
        n = MIN((uint64_t)(x1 - x0), (sf->len - row) / bpp - x0);
        p = gr_px(sf, x0, y, true);
        gr_px(sf, x0 + n - 1, y, true);
        if (bpp == 1) {
            memset(p, px[0], n);
        } else if (bpp == 2) {
            for (uint64_t i = 0; i < n; i++) {
                memcpy(p + i * 2, px, 2);
            }
        } else {
            for (uint64_t i = 0; i < n; i++) {
                memcpy(p + i * 4, px, 4);
            }
        }
    }
}

static void gdi_rect(NV18Gr *g, GrCtx *c, int x0, int y0, int x1, int y1,
                     uint32_t color)
{
    bool raw = c->gdi_op == OP_SRCCOPY || c->gdi_op == OP_SRCCOPY_AND;
    unsigned pf = gdi_pf(c->gdi_format);
    uint8_t src[4];
    Surface sf;

    if (!s2d_dst(g, c, 1, &sf)) {
        return;
    }
    stl_le_p(src, color);
    if (!op_needs_dst(c->gdi_op) && !sf.swizzled) {
        gdi_fill(c, &sf, MAX(x0, 0), MAX(y0, 0), x1, y1, pf, src, raw);
        gr_flush(g, &sf);
        return;
    }
    for (int y = MAX(y0, 0); y < y1; y++) {
        for (int x = MAX(x0, 0); x < x1; x++) {
            uint8_t *p;

            if (!raw) {
                put_px(c, &sf, x, y, pf, src, c->gdi_op);
            } else if ((p = gr_px(&sf, x, y, true))) {
                put_raw(p, sf.bpp, color);
            }
        }
    }
    gr_flush(g, &sf);
}

static void gdi_clipped(NV18Gr *g, GrCtx *c, uint32_t p0, uint32_t p1)
{
    int cx0 = (int16_t)c->gdi_clip[0], cy0 = (int16_t)(c->gdi_clip[0] >> 16);
    int cx1 = (int16_t)c->gdi_clip[1], cy1 = (int16_t)(c->gdi_clip[1] >> 16);

    gdi_rect(g, c, MAX((int16_t)p0, cx0), MAX((int16_t)(p0 >> 16), cy0),
             MIN((int16_t)p1, cx1), MIN((int16_t)(p1 >> 16), cy1),
             c->gdi_color_b);
}

static bool gdi_method(NV18Gr *g, GrCtx *c, uint32_t mthd, uint32_t val)
{
    switch (mthd) {
    case 0x2fc:
        c->gdi_op = val;
        return true;
    case 0x300:
        c->gdi_format = val;
        return true;
    case 0x304:
        return true;
    case 0x3fc:
        c->gdi_color = val;
        return true;
    case 0x5f4:
    case 0x5f8:
        c->gdi_clip[(mthd - 0x5f4) / 4] = val;
        return true;
    case 0x5fc:
        c->gdi_color_b = val;
        return true;
    }
    if (mthd >= 0x400 && mthd < 0x500) {
        if (mthd & 4) {
            int x = c->gdi_point >> 16, y = c->gdi_point & 0xffff;

            gdi_rect(g, c, x, y, x + (val >> 16), y + (val & 0xffff),
                     c->gdi_color);
        } else {
            c->gdi_point = val;
        }
        return true;
    }
    if (mthd >= 0x600 && mthd < 0x700) {
        if (mthd & 4) {
            gdi_clipped(g, c, c->gdi_point, val);
        } else {
            c->gdi_point = val;
        }
        return true;
    }
    return false;
}

static void image_blit(NV18Gr *g, GrCtx *c, uint32_t size)
{
    int sx = c->blit_in & 0xffff, sy = c->blit_in >> 16;
    int dx = c->blit_out & 0xffff, dy = c->blit_out >> 16;
    int w = size & 0xffff, h = size >> 16;
    Surface src, dst;

    if (c->blit_op != OP_SRCCOPY && c->blit_op != OP_SRCCOPY_AND &&
        gr_warn_once(c, WARN_BLIT_OP)) {
        qemu_log_mask(LOG_UNIMP, "nv18: blit operation %u drawn as "
                      "SRCCOPY\n", c->blit_op);
    }
    if (!w || !h || !gr_surface(g, c->s2d_dma[0], c->s2d_off[0],
                                surf2d_pf(c->s2d_format), c->s2d_pitch[0],
                                &src) ||
        !s2d_dst(g, c, 1, &dst) ||
        !gr_px(&src, sx + w - 1, sy + h - 1, false) ||
        !gr_px(&dst, dx + w - 1, dy + h - 1, true) ||
        !gr_px(&dst, dx, dy, true)) {
        return;
    }
    for (int k = 0; k < h; k++) {
        int j = (src.base + sy * src.pitch < dst.base + dy * dst.pitch) ?
                h - 1 - k : k;

        memmove(dst.base + (dy + j) * dst.pitch + dx * dst.bpp,
                src.base + (sy + j) * src.pitch + sx * src.bpp,
                w * dst.bpp);
    }
    gr_flush(g, &dst);
}

static void tfc_data(NV18Gr *g, GrCtx *c, uint32_t val)
{
    GrTexUpload *t = &c->tfc;
    unsigned w = t->size & 0xffff, h = t->size >> 16;
    int cx = t->clip_h & 0xffff, cw = t->clip_h >> 16;
    int cy = t->clip_v & 0xffff, ch = t->clip_v >> 16;
    uint8_t b[4];
    Surface sf;

    if (!w || t->y >= h || !bound_surface(g, c, t->surf, &sf)) {
        return;
    }
    stl_le_p(b, val);
    for (unsigned i = 0; i < 4; i += sf.bpp) {
        int x = (int16_t)t->point + t->x, y = (int16_t)(t->point >> 16) + t->y;

        if (x >= cx && x <= cx + cw && y >= cy && y <= cy + ch) {
            uint8_t *p = gr_px(&sf, x, y, true);

            if (p) {
                memcpy(p, b + i, sf.bpp);
            }
        }
        if (++t->x == w) {
            t->x = 0;
            t->y++;
            break;
        }
    }
    gr_flush(g, &sf);
}

static bool tfc_method(NV18Gr *g, unsigned chid, GrCtx *c, uint32_t mthd,
                       uint32_t val)
{
    GrTexUpload *t = &c->tfc;

    switch (mthd) {
    case 0x184:
        t->surf = bind_class(g, chid, val);
        return true;
    case 0x300:
        t->format = val;
        return true;
    case 0x304:
        t->point = val;
        t->x = t->y = 0;
        return true;
    case 0x308:
        t->size = val;
        t->x = t->y = 0;
        return true;
    case 0x30c:
        t->clip_h = val;
        return true;
    case 0x310:
        t->clip_v = val;
        return true;
    }
    if (mthd >= 0x400 && mthd < 0x2000) {
        tfc_data(g, c, val);
        return true;
    }
    return mthd < 0x200;
}

static unsigned ifc_pf(uint32_t format)
{
    switch (format) {
    case 1:
        return PF_R5G6B5;
    case 2:
        return PF_A1R5G5B5;
    case 3:
        return PF_X1R5G5B5;
    case 4:
        return PF_A8R8G8B8;
    case 5:
        return PF_X8R8G8B8;
    }
    return PF_NONE;
}

static void ifc_data(NV18Gr *g, GrCtx *c, uint32_t val)
{
    GrIfc *f = &c->ifc;
    unsigned pf = ifc_pf(f->format), bpp = pf_bpp(pf);
    unsigned w = f->size_in & 0xffff, h = f->size_in >> 16;
    unsigned ow = f->size_out & 0xffff, oh = f->size_out >> 16;
    uint8_t b[4];
    Surface sf;

    if (!bpp) {
        if (gr_warn_once(c, WARN_IFC_FORMAT)) {
            qemu_log_mask(LOG_UNIMP, "nv18: ifc colour format %u\n",
                          f->format);
        }
        return;
    }
    if (!w || f->y >= h || !bound_surface(g, c, f->surf, &sf)) {
        return;
    }
    stl_le_p(b, val);
    for (unsigned i = 0; i < 4; i += bpp) {
        if (f->x < ow && f->y < oh) {
            put_px(c, &sf, (int16_t)f->point + f->x,
                   (int16_t)(f->point >> 16) + f->y, pf, b + i, f->op);
        }
        if (++f->x == w) {
            f->x = 0;
            f->y++;
            break;
        }
    }
    gr_flush(g, &sf);
}

static bool ifc_method(NV18Gr *g, unsigned chid, GrCtx *c, uint32_t mthd,
                       uint32_t val)
{
    GrIfc *f = &c->ifc;

    switch (mthd) {
    case 0x19c:
        f->surf = bind_class(g, chid, val);
        return true;
    case 0x2f8:
        return true;
    case 0x2fc:
        f->op = val;
        return true;
    case 0x300:
        f->format = val;
        return true;
    case 0x304:
        f->point = val;
        return true;
    case 0x308:
        f->size_out = val;
        return true;
    case 0x30c:
        f->size_in = val;
        f->x = f->y = 0;
        return true;
    }
    if (mthd >= 0x400 && mthd < 0x2000) {
        ifc_data(g, c, val);
        return true;
    }
    return mthd < 0x200;
}

static unsigned sifm_pf(uint32_t format)
{
    switch (format) {
    case 1:
        return PF_A1R5G5B5;
    case 2:
        return PF_X1R5G5B5;
    case 3:
        return PF_A8R8G8B8;
    case 4:
        return PF_X8R8G8B8;
    case 7:
        return PF_R5G6B5;
    case 8:
        return PF_Y8;
    case 9:
        return PF_I8;
    }
    return PF_NONE;
}

static void sifm_draw(NV18Gr *g, GrCtx *c, uint32_t point)
{
    GrSifm *f = &c->sifm;
    unsigned pf = sifm_pf(f->format), bpp = pf_bpp(pf);
    int sw = f->size & 0xffff, sh = f->size >> 16;
    uint32_t pitch = f->fmt & 0xffff;
    int ox = (int16_t)f->out_point, oy = (int16_t)(f->out_point >> 16);
    int ow = f->out_size & 0xffff, oh = f->out_size >> 16;
    int cx = (int16_t)f->clip_point, cy = (int16_t)(f->clip_point >> 16);
    int cw = f->clip_size & 0xffff, ch = f->clip_size >> 16;
    double pu = (point & 0xffff) / 16.0, pv = (point >> 16) / 16.0;
    double du = (int32_t)f->dudx / 1048576.0;
    double dv = (int32_t)f->dvdy / 1048576.0;
    int x0 = MAX(ox, cx), x1 = MIN(ox + ow, cx + cw);
    int y0 = MAX(oy, cy), y1 = MIN(oy + oh, cy + ch);
    g_autofree uint8_t *row = NULL;
    int cached = -1;
    Surface sf;

    if (!bpp) {
        if (gr_warn_once(c, WARN_SIFM_FORMAT)) {
            qemu_log_mask(LOG_UNIMP, "nv18: sifm colour format %u\n",
                          f->format);
        }
        return;
    }
    if (((f->fmt >> 24) & 0xff) && gr_warn_once(c, WARN_SIFM_FILTER)) {
        qemu_log_mask(LOG_UNIMP, "nv18: sifm bilinear filter drawn as "
                      "point sampling\n");
    }
    if (!sw || !sh || x0 >= x1 || y0 >= y1 ||
        !bound_surface(g, c, f->surf, &sf)) {
        return;
    }
    row = g_malloc(sw * bpp);
    for (int y = y0; y < y1; y++) {
        int sv = (int)floor(pv + (y - oy + 0.5) * dv);

        sv = MAX(0, MIN(sv, sh - 1));
        if (sv != cached) {
            if (!nv18_dma_rw(g->nv, f->dma, f->off + sv * pitch, row,
                             sw * bpp, false)) {
                break;
            }
            cached = sv;
        }
        for (int x = x0; x < x1; x++) {
            int su = (int)floor(pu + (x - ox + 0.5) * du);

            su = MAX(0, MIN(su, sw - 1));
            put_px(c, &sf, x, y, pf, row + su * bpp, f->op);
        }
    }
    gr_flush(g, &sf);
}

static bool sifm_method(NV18Gr *g, unsigned chid, GrCtx *c, uint32_t mthd,
                        uint32_t val)
{
    GrSifm *f = &c->sifm;

    switch (mthd) {
    case 0x184:
        f->dma = nv18_obj_inst(g->nv, chid, val);
        return true;
    case 0x198:
        f->surf = bind_class(g, chid, val);
        return true;
    case 0x2fc:
        return true;
    case 0x300:
        f->format = val;
        return true;
    case 0x304:
        f->op = val;
        return true;
    case 0x308:
        f->clip_point = val;
        return true;
    case 0x30c:
        f->clip_size = val;
        return true;
    case 0x310:
        f->out_point = val;
        return true;
    case 0x314:
        f->out_size = val;
        return true;
    case 0x318:
        f->dudx = val;
        return true;
    case 0x31c:
        f->dvdy = val;
        return true;
    case 0x400:
        f->size = val;
        return true;
    case 0x404:
        f->fmt = val;
        return true;
    case 0x408:
        f->off = val;
        return true;
    case 0x40c:
        sifm_draw(g, c, val);
        return true;
    }
    return mthd < 0x200;
}

static void m2mf_copy(NV18Gr *g, GrCtx *c)
{
    GrM2mf *m = &c->m2mf;
    uint32_t in = m->format & 0xff, out = m->format >> 8 & 0xff;
    uint32_t span = m->len ? (m->len - 1) * out + 1 : 0;
    g_autofree uint8_t *src = NULL, *dst = NULL;

    if ((in != 1 && in != 2 && in != 4) || (out != 1 && out != 2 && out != 4)) {
        if (gr_warn_once(c, WARN_M2MF_INC)) {
            qemu_log_mask(LOG_UNIMP, "nv18: m2mf format 0x%x\n", m->format);
        }
        return;
    }
    if (!m->len) {
        return;
    }
    src = g_malloc(m->len * in);
    dst = g_malloc(span);
    for (uint32_t i = 0; i < m->count; i++) {
        uint32_t to = m->off_out + i * m->pitch_out;

        if (!nv18_dma_rw(g->nv, m->dma_in, m->off_in + i * m->pitch_in, src,
                         (m->len - 1) * in + 1, false) ||
            (out > 1 && !nv18_dma_rw(g->nv, m->dma_out, to, dst, span,
                                     false))) {
            goto bad;
        }
        for (uint32_t x = 0; x < m->len; x++) {
            dst[x * out] = src[x * in];
        }
        if (!nv18_dma_rw(g->nv, m->dma_out, to, dst, span, true)) {
            goto bad;
        }
        continue;
bad:
        qemu_log_mask(LOG_GUEST_ERROR, "nv18: m2mf line %u out of range\n", i);
        return;
    }
}

static bool m2mf_method(NV18Gr *g, unsigned chid, GrCtx *c, uint32_t mthd,
                        uint32_t val)
{
    GrM2mf *m = &c->m2mf;

    switch (mthd) {
    case 0x184:
        m->dma_in = nv18_obj_inst(g->nv, chid, val);
        return true;
    case 0x188:
        m->dma_out = nv18_obj_inst(g->nv, chid, val);
        return true;
    case 0x30c:
        m->off_in = val;
        return true;
    case 0x310:
        m->off_out = val;
        return true;
    case 0x314:
        m->pitch_in = val;
        return true;
    case 0x318:
        m->pitch_out = val;
        return true;
    case 0x31c:
        m->len = val;
        return true;
    case 0x320:
        m->count = val;
        return true;
    case 0x324:
        m->format = val;
        return true;
    case 0x328:
        m2mf_copy(g, c);
        return true;
    }
    return mthd < 0x200;
}

bool nv18_2d_method(NV18Gr *g, unsigned chid, GrCtx *c, uint32_t class,
                    uint32_t mthd, uint32_t val)
{
    switch (class) {
    case CLASS_SURF2D_NV04:
    case CLASS_SURF2D_NV10:
        switch (mthd) {
        case 0x184:
        case 0x188:
            c->s2d_dma[(mthd - 0x184) / 4] = nv18_obj_inst(g->nv, chid, val);
            return true;
        case 0x300:
            c->s2d_format = val;
            return true;
        case 0x304:
            c->s2d_pitch[0] = val & 0xffff;
            c->s2d_pitch[1] = val >> 16;
            return true;
        case 0x308:
        case 0x30c:
            c->s2d_off[(mthd - 0x308) / 4] = val;
            return true;
        }
        return mthd < 0x200;
    case CLASS_SWZSURF:
        switch (mthd) {
        case 0x184:
            c->swz_dma = nv18_obj_inst(g->nv, chid, val);
            return true;
        case 0x300:
            c->swz_format = val;
            return true;
        case 0x304:
            c->swz_off = val;
            return true;
        }
        return mthd < 0x200;
    case CLASS_BETA1:
    case CLASS_BETA4:
        if (mthd == 0x300) {
            *(class == CLASS_BETA1 ? &c->beta1 : &c->beta4) = val;
            return true;
        }
        return mthd < 0x200;
    case CLASS_PATTERN:
        return mthd < 0x200 || (mthd >= 0x300 && mthd < 0x800);
    case CLASS_GDI:
        return mthd < 0x200 || gdi_method(g, c, mthd, val);
    case CLASS_BLIT_NV04:
    case CLASS_BLIT_NV15:
        switch (mthd) {
        case 0x2fc:
            c->blit_op = val;
            return true;
        case 0x300:
            c->blit_in = val;
            return true;
        case 0x304:
            c->blit_out = val;
            return true;
        case 0x308:
            image_blit(g, c, val);
            return true;
        }
        return mthd < 0x200;
    case CLASS_TEXUPLOAD:
        return tfc_method(g, chid, c, mthd, val);
    case CLASS_IFC_NV04:
    case CLASS_IFC_NV05:
    case CLASS_IFC_NV10:
        return ifc_method(g, chid, c, mthd, val);
    case CLASS_SIFM_NV05:
    case CLASS_SIFM_NV10:
        return sifm_method(g, chid, c, mthd, val);
    case CLASS_M2MF:
        return m2mf_method(g, chid, c, mthd, val);
    case CLASS_IIFC:
        return mthd < 0x200 || (mthd >= 0x3e0 && mthd < 0x400);
    }
    return false;
}
