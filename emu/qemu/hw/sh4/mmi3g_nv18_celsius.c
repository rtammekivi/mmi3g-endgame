/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include <math.h>
#include "mmi3g_nv18_gr.h"

#define NR_MTHDS (0x2000 / 4)
#define MAX_VERTS 65536
#define VTX_WORDS 32

#define M(a) (s->m[(a) / 4])
#define MF(a) (*(float *)&s->m[(a) / 4])

enum { A_POS, A_COL0, A_COL1, A_TEX0, A_TEX1, A_NOR, A_WGH, A_FOG, NR_ATTR };

enum {
    PRIM_POINTS = 1,
    PRIM_LINES,
    PRIM_LINE_LOOP,
    PRIM_LINE_STRIP,
    PRIM_TRIANGLES,
    PRIM_TRIANGLE_STRIP,
    PRIM_TRIANGLE_FAN,
    PRIM_QUADS,
    PRIM_QUAD_STRIP,
    PRIM_POLYGON,
};

enum {
    V_ZERO,
    V_CONST0,
    V_CONST1,
    V_FOG,
    V_PRIMARY,
    V_SECONDARY,
    V_TEX0 = 8,
    V_TEX1,
    V_SPARE0 = 12,
    V_SPARE1,
    V_SPARE0_PLUS_SECONDARY,
    V_E_TIMES_F,
    NR_VARS,
};

enum {
    WARN_PRIM = 8,
    WARN_DEPTH,
    WARN_STENCIL,
    WARN_CULL,
    WARN_LOGIC,
    WARN_LIGHTING,
    WARN_FOG,
    WARN_TEXFMT,
    WARN_RT,
    WARN_TEXMAT,
    WARN_VTXTYPE,
    WARN_VTXBUF,
    WARN_BLEND,
};

typedef struct {
    float x, y, z, rw;
    float a[NR_ATTR][4];
} Vtx;

typedef struct {
    bool on, rect;
    Surface sf;
    unsigned pf, w, h, wrap_s, wrap_t;
    bool linear;
} TexUnit;

typedef struct {
    Surface sf;
    unsigned pf;
    int x0, y0, x1, y1;
    TexUnit tex[2];
    bool flat;
} DrawState;

struct NV18Celsius {
    uint32_t m[NR_MTHDS];
    uint32_t dma_tex[2], dma_color, dma_vtx;
    float cur[NR_ATTR][4];
    unsigned prim;
    Vtx *v;
    unsigned nv;
    uint32_t words[VTX_WORDS];
    unsigned nwords;
};

static const unsigned inline_order[NR_ATTR] = {
    A_COL0, A_COL1, A_TEX0, A_TEX1, A_NOR, A_WGH, A_FOG, A_POS,
};

static float f32(uint32_t v)
{
    float f;

    memcpy(&f, &v, 4);
    return f;
}

static float clampf(float v, float lo, float hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

static void unpack_argb(uint32_t c, float out[4])
{
    out[0] = ((c >> 16) & 0xff) / 255.0f;
    out[1] = ((c >> 8) & 0xff) / 255.0f;
    out[2] = (c & 0xff) / 255.0f;
    out[3] = (c >> 24) / 255.0f;
}

static void unpack_abgr(uint32_t c, float out[4])
{
    out[0] = (c & 0xff) / 255.0f;
    out[1] = ((c >> 8) & 0xff) / 255.0f;
    out[2] = ((c >> 16) & 0xff) / 255.0f;
    out[3] = (c >> 24) / 255.0f;
}

static uint32_t pack_argb(const float c[4])
{
    uint32_t r = 0;
    static const int sh[4] = { 16, 8, 0, 24 };

    for (int i = 0; i < 4; i++) {
        r |= (uint32_t)lrintf(clampf(c[i], 0, 1) * 255.0f) << sh[i];
    }
    return r;
}

static void transform(NV18Celsius *s, const float in[4], Vtx *o)
{
    float c[4];

    if (M(0x3e8) & 4) {
        for (int r = 0; r < 4; r++) {
            c[r] = 0;
            for (int k = 0; k < 4; k++) {
                c[r] += MF(0x500 + (r * 4 + k) * 4) * in[k];
            }
        }
        if (c[3] == 0) {
            c[3] = 1;
        }
        o->rw = 1 / c[3];
        o->x = c[0] * o->rw + MF(0x6e8) + 2048;
        o->y = c[1] * o->rw + MF(0x6ec) + 2048;
        o->z = c[2] * o->rw + MF(0x6f0);
    } else {
        o->rw = in[3] ? 1 / in[3] : 1;
        o->x = in[0];
        o->y = in[1];
        o->z = in[2];
    }
}

static void emit(NV18Celsius *s, const float pos[4])
{
    Vtx *v;

    if (!s->prim) {
        return;
    }
    if (s->nv == MAX_VERTS) {
        qemu_log_mask(LOG_UNIMP, "nv18: celsius batch over %u vertices\n",
                      MAX_VERTS);
        return;
    }
    if (!s->v) {
        s->v = g_new(Vtx, MAX_VERTS);
    }
    v = &s->v[s->nv++];
    memcpy(v->a, s->cur, sizeof(v->a));
    memcpy(v->a[A_POS], pos, sizeof(v->a[A_POS]));
    transform(s, pos, v);
}

static bool tex_setup(NV18Gr *g, GrCtx *c, NV18Celsius *s, unsigned i,
                      TexUnit *t)
{
    uint32_t fmt = M(0x220 + i * 4);
    uint32_t npot = M(0x240 + i * 4);
    uint32_t dma = (fmt & 1) ? s->dma_tex[0] : s->dma_tex[1];
    unsigned lw = (fmt >> 16) & 0xf, lh = (fmt >> 20) & 0xf;
    uint32_t pitch = M(0x230 + i * 4) >> 16;
    uint32_t off = M(0x218 + i * 4);

    memset(t, 0, sizeof(*t));
    if (!(M(0x228 + i * 4) & 0x40000000)) {
        return false;
    }
    t->rect = true;
    switch ((fmt >> 7) & 0x1f) {
    case 0x00:
        t->pf = PF_Y8;
        t->rect = false;
        break;
    case 0x01:
        t->pf = PF_I8;
        t->rect = false;
        break;
    case 0x02:
        t->pf = PF_A1R5G5B5;
        t->rect = false;
        break;
    case 0x03:
    case 0x13:
        t->pf = PF_I8;
        break;
    case 0x04:
        t->pf = PF_A4R4G4B4;
        t->rect = false;
        break;
    case 0x05:
        t->pf = PF_R5G6B5;
        t->rect = false;
        break;
    case 0x06:
        t->pf = PF_A8R8G8B8;
        t->rect = false;
        break;
    case 0x07:
        t->pf = PF_X8R8G8B8;
        t->rect = false;
        break;
    case 0x10:
        t->pf = PF_A1R5G5B5;
        break;
    case 0x11:
        t->pf = PF_R5G6B5;
        break;
    case 0x12:
        t->pf = PF_A8R8G8B8;
        break;
    case 0x1a:
        t->pf = PF_UYVY;
        break;
    case 0x1b:
        t->pf = PF_B8G8;
        break;
    default:
        if (gr_warn_once(c, WARN_TEXFMT)) {
            qemu_log_mask(LOG_UNIMP, "nv18: celsius texture format 0x%x\n",
                          (fmt >> 7) & 0x1f);
        }
        return false;
    }
    if (t->rect) {
        t->w = npot >> 16;
        t->h = npot & 0xffff;
        if (!gr_surface(g, dma, off, t->pf, pitch, &t->sf)) {
            return false;
        }
    } else {
        t->w = 1 << lw;
        t->h = 1 << lh;
        if (!gr_swz_surface(g, dma, off, t->pf, lw, lh, &t->sf)) {
            return false;
        }
    }
    t->wrap_s = (fmt >> 24) & 0xf;
    t->wrap_t = fmt >> 28;
    t->linear = ((M(0x248 + i * 4) >> 28) & 0xf) == 2;
    t->on = t->w && t->h;
    return t->on;
}

static int wrap(int i, unsigned n, unsigned mode)
{
    if (mode == 1) {
        i %= (int)n;
        return i < 0 ? i + n : i;
    }
    if (mode == 2) {
        int p = i % (int)(2 * n);

        p = p < 0 ? p + 2 * n : p;
        return p < (int)n ? p : 2 * n - 1 - p;
    }
    return MAX(0, MIN(i, (int)n - 1));
}

static uint32_t texel(TexUnit *t, int x, int y)
{
    int wx = wrap(x, t->w, t->wrap_s), wy = wrap(y, t->h, t->wrap_t);
    uint8_t *p;

    if (t->pf == PF_UYVY) {
        p = gr_px(&t->sf, wx & ~1, wy, false);
        return p && gr_px(&t->sf, wx | 1, wy, false) ?
               pf_load_yuv422(t->pf, p, wx & 1) : 0;
    }
    p = gr_px(&t->sf, wx, wy, false);
    return p ? pf_load(t->pf, p) : 0;
}

static void tex_sample(TexUnit *t, float sc, float tc, float out[4])
{
    float u = t->rect ? sc : sc * t->w, v = t->rect ? tc : tc * t->h;

    if (!t->on) {
        memset(out, 0, 4 * sizeof(float));
        return;
    }
    if (t->linear) {
        float fu = u - 0.5f, fv = v - 0.5f;
        int iu = (int)floorf(fu), iv = (int)floorf(fv);
        float au = fu - iu, av = fv - iv;
        float c00[4], c10[4], c01[4], c11[4];

        unpack_argb(texel(t, iu, iv), c00);
        unpack_argb(texel(t, iu + 1, iv), c10);
        unpack_argb(texel(t, iu, iv + 1), c01);
        unpack_argb(texel(t, iu + 1, iv + 1), c11);
        for (int k = 0; k < 4; k++) {
            out[k] = (c00[k] * (1 - au) + c10[k] * au) * (1 - av) +
                     (c01[k] * (1 - au) + c11[k] * au) * av;
        }
        return;
    }
    unpack_argb(texel(t, (int)floorf(u), (int)floorf(v)), out);
}

static float map_in(float x, unsigned mapping)
{
    switch (mapping) {
    case 0:
        return MAX(x, 0.0f);
    case 1:
        return 1 - clampf(x, 0, 1);
    case 2:
        return 2 * MAX(x, 0.0f) - 1;
    case 3:
        return -2 * MAX(x, 0.0f) + 1;
    case 4:
        return MAX(x, 0.0f) - 0.5f;
    case 5:
        return -MAX(x, 0.0f) + 0.5f;
    case 6:
        return x;
    default:
        return -x;
    }
}

static void rc_input(float (*reg)[4], unsigned in, bool alpha_part,
                     float out[4])
{
    unsigned var = in & 0xf, usage = (in >> 4) & 1, mapping = (in >> 5) & 7;
    float v;

    if (alpha_part) {
        v = map_in(reg[var][usage ? 3 : 2], mapping);
        out[3] = v;
        return;
    }
    for (int k = 0; k < 3; k++) {
        out[k] = map_in(reg[var][usage ? 3 : k], mapping);
    }
}

static void rc_store(float (*reg)[4], unsigned var, const float v[4],
                     bool alpha_part)
{
    if (!var) {
        return;
    }
    if (alpha_part) {
        reg[var][3] = clampf(v[3], -1, 1);
    } else {
        for (int k = 0; k < 3; k++) {
            reg[var][k] = clampf(v[k], -1, 1);
        }
    }
}

static void rc_stage(NV18Celsius *s, float (*reg)[4], float (*next)[4],
                     unsigned st, bool alpha_part)
{
    uint32_t in = M((alpha_part ? 0x260 : 0x268) + st * 4);
    uint32_t out = M((alpha_part ? 0x278 : 0x280) + st * 4);
    static const float scale[4] = { 1, 2, 4, 0.5f };
    float a[4], b[4], c[4], d[4], ab[4], cd[4], sum[4];
    int lo = alpha_part ? 3 : 0, hi = alpha_part ? 4 : 3;
    float bias = (out & 0x8000) ? -0.5f : 0;
    float sc = scale[(out >> 16) & 3];

    rc_input(reg, in >> 24, alpha_part, a);
    rc_input(reg, in >> 16, alpha_part, b);
    rc_input(reg, in >> 8, alpha_part, c);
    rc_input(reg, in, alpha_part, d);
    for (int k = lo; k < hi; k++) {
        ab[k] = a[k] * b[k];
        cd[k] = c[k] * d[k];
    }
    if (!alpha_part && (out & 0x2000)) {
        ab[0] = ab[1] = ab[2] = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    }
    if (!alpha_part && (out & 0x1000)) {
        cd[0] = cd[1] = cd[2] = c[0] * d[0] + c[1] * d[1] + c[2] * d[2];
    }
    for (int k = lo; k < hi; k++) {
        sum[k] = (out & 0x4000) ? (reg[V_SPARE0][3] >= 0.5f ? cd[k] : ab[k]) :
                 ab[k] + cd[k];
        ab[k] = (ab[k] + bias) * sc;
        cd[k] = (cd[k] + bias) * sc;
        sum[k] = (sum[k] + bias) * sc;
    }
    rc_store(next, out & 0xf, cd, alpha_part);
    rc_store(next, (out >> 4) & 0xf, ab, alpha_part);
    rc_store(next, (out >> 8) & 0xf, sum, alpha_part);
}

static float final_in(float (*reg)[4], unsigned in, unsigned k)
{
    unsigned var = in & 0xf, usage = (in >> 4) & 1, mapping = (in >> 5) & 7;

    return map_in(reg[var][usage ? 3 : k], mapping & 1);
}

static void combine(NV18Celsius *s, float (*reg)[4], float out[4])
{
    uint32_t f0 = M(0x288), f1 = M(0x28c);
    unsigned stages = (M(0x284) & 0x20000000) ? 2 : 1;

    reg[V_SPARE0][3] = reg[V_TEX0][3];
    for (unsigned st = 0; st < stages; st++) {
        float next[NR_VARS][4];

        memcpy(next, reg, sizeof(next));
        rc_stage(s, reg, next, st, false);
        rc_stage(s, reg, next, st, true);
        memcpy(reg, next, sizeof(next));
    }
    for (int k = 0; k < 3; k++) {
        reg[V_SPARE0_PLUS_SECONDARY][k] = clampf(reg[V_SPARE0][k] +
                                                 reg[V_SECONDARY][k], 0, 1);
    }
    for (int k = 0; k < 3; k++) {
        reg[V_E_TIMES_F][k] = final_in(reg, f1 >> 24, k) *
                              final_in(reg, f1 >> 16, k);
    }
    for (int k = 0; k < 3; k++) {
        float a = final_in(reg, f0 >> 24, k), b = final_in(reg, f0 >> 16, k);
        float c = final_in(reg, f0 >> 8, k), d = final_in(reg, f0, k);

        out[k] = clampf(a * b + (1 - a) * c + d, 0, 1);
    }
    out[3] = clampf(final_in(reg, f1 >> 8, 2), 0, 1);
}

static bool compare(uint32_t func, unsigned a, unsigned b)
{
    switch (func) {
    case 0x200:
        return false;
    case 0x201:
        return a < b;
    case 0x202:
        return a == b;
    case 0x203:
        return a <= b;
    case 0x204:
        return a > b;
    case 0x205:
        return a != b;
    case 0x206:
        return a >= b;
    }
    return true;
}

static float blend_factor(NV18Celsius *s, uint32_t f, const float src[4],
                          const float dst[4], int k)
{
    float bc[4];

    switch (f) {
    case 0x0000:
        return 0;
    case 0x0001:
        return 1;
    case 0x0300:
        return src[k];
    case 0x0301:
        return 1 - src[k];
    case 0x0302:
        return src[3];
    case 0x0303:
        return 1 - src[3];
    case 0x0304:
        return dst[3];
    case 0x0305:
        return 1 - dst[3];
    case 0x0306:
        return dst[k];
    case 0x0307:
        return 1 - dst[k];
    case 0x0308:
        return k == 3 ? 1 : MIN(src[3], 1 - dst[3]);
    }
    unpack_argb(M(0x34c), bc);
    switch (f) {
    case 0x8001:
        return bc[k];
    case 0x8002:
        return 1 - bc[k];
    case 0x8003:
        return bc[3];
    case 0x8004:
        return 1 - bc[3];
    }
    return 1;
}

static void do_blend(NV18Celsius *s, float src[4], const float dst[4])
{
    float o[4];

    for (int k = 0; k < 4; k++) {
        float fs = blend_factor(s, M(0x344), src, dst, k);
        float fd = blend_factor(s, M(0x348), src, dst, k);

        switch (M(0x350)) {
        case 0x8007:
            o[k] = MIN(src[k], dst[k]);
            break;
        case 0x8008:
            o[k] = MAX(src[k], dst[k]);
            break;
        case 0x800a:
            o[k] = src[k] * fs - dst[k] * fd;
            break;
        case 0x800b:
            o[k] = dst[k] * fd - src[k] * fs;
            break;
        default:
            o[k] = src[k] * fs + dst[k] * fd;
            break;
        }
    }
    memcpy(src, o, sizeof(o));
}

static void shade(NV18Celsius *s, DrawState *d, const Vtx *in, int x, int y)
{
    float reg[NR_VARS][4] = { { 0 } };
    float col[4], dst[4];
    uint32_t mask = M(0x358), old, px;
    uint8_t *p = gr_px(&d->sf, x, y, true);

    if (!p) {
        return;
    }
    unpack_argb(M(0x270), reg[V_CONST0]);
    unpack_argb(M(0x274), reg[V_CONST1]);
    unpack_abgr(M(0x2a8), reg[V_FOG]);
    reg[V_FOG][3] = 1;
    memcpy(reg[V_PRIMARY], in->a[A_COL0], sizeof(reg[0]));
    memcpy(reg[V_SECONDARY], in->a[A_COL1], sizeof(reg[0]));
    for (int i = 0; i < 2; i++) {
        const float *tc = in->a[A_TEX0 + i];
        float q = tc[3] ? tc[3] : 1;

        tex_sample(&d->tex[i], tc[0] / q, tc[1] / q, reg[V_TEX0 + i]);
    }
    combine(s, reg, col);
    if ((M(0x300) & 1) &&
        !compare(M(0x33c), lrintf(col[3] * 255), M(0x340) & 0xff)) {
        return;
    }
    old = pf_load(d->pf, p);
    if (M(0x304) & 1) {
        unpack_argb(old, dst);
        do_blend(s, col, dst);
    }
    px = pack_argb(col);
    if (mask != 0x01010101) {
        uint32_t keep = 0;

        for (int i = 0; i < 4; i++) {
            if (!(mask & (1u << (i * 8)))) {
                keep |= 0xffu << (i * 8);
            }
        }
        px = (px & ~keep) | (old & keep);
    }
    pf_store(d->pf, p, px);
}

static float edge(const Vtx *a, const Vtx *b, float x, float y)
{
    return (b->x - a->x) * (y - a->y) - (b->y - a->y) * (x - a->x);
}

static bool top_left(const Vtx *a, const Vtx *b, bool ccw)
{
    float dx = b->x - a->x, dy = b->y - a->y;

    if (!ccw) {
        dx = -dx;
        dy = -dy;
    }
    return (dy == 0 && dx < 0) || dy > 0;
}

static void draw_tri(NV18Celsius *s, DrawState *d, const Vtx *v0,
                     const Vtx *v1, const Vtx *v2, const Vtx *pv)
{
    float area = edge(v0, v1, v2->x, v2->y);
    bool ccw = area > 0;
    int bx0, by0, bx1, by1;
    bool tl[3];
    Vtx f;

    if (area == 0 || !isfinite(area)) {
        return;
    }
    bx0 = MAX(d->x0, (int)floorf(MIN(v0->x, MIN(v1->x, v2->x))));
    by0 = MAX(d->y0, (int)floorf(MIN(v0->y, MIN(v1->y, v2->y))));
    bx1 = MIN(d->x1, (int)ceilf(MAX(v0->x, MAX(v1->x, v2->x))));
    by1 = MIN(d->y1, (int)ceilf(MAX(v0->y, MAX(v1->y, v2->y))));
    tl[0] = top_left(v1, v2, ccw);
    tl[1] = top_left(v2, v0, ccw);
    tl[2] = top_left(v0, v1, ccw);
    for (int y = by0; y < by1; y++) {
        for (int x = bx0; x < bx1; x++) {
            float px = x + 0.5f, py = y + 0.5f;
            float w0 = edge(v1, v2, px, py) / area;
            float w1 = edge(v2, v0, px, py) / area;
            float w2 = edge(v0, v1, px, py) / area;
            float rw;

            if (w0 < 0 || w1 < 0 || w2 < 0 || (w0 == 0 && !tl[0]) ||
                (w1 == 0 && !tl[1]) || (w2 == 0 && !tl[2])) {
                continue;
            }
            rw = w0 * v0->rw + w1 * v1->rw + w2 * v2->rw;
            for (int a = A_COL0; a < NR_ATTR; a++) {
                bool flat = d->flat && (a == A_COL0 || a == A_COL1);

                for (int k = 0; k < 4; k++) {
                    f.a[a][k] = flat ? pv->a[a][k] :
                                (w0 * v0->a[a][k] * v0->rw +
                                 w1 * v1->a[a][k] * v1->rw +
                                 w2 * v2->a[a][k] * v2->rw) / rw;
                }
            }
            shade(s, d, &f, x, y);
        }
    }
}

static bool draw_setup(NV18Gr *g, GrCtx *c, NV18Celsius *s, DrawState *d)
{
    uint32_t rt = M(0x208);

    memset(d, 0, sizeof(*d));
    switch (rt & 0xf) {
    case 3:
        d->pf = PF_R5G6B5;
        break;
    case 5:
        d->pf = PF_X8R8G8B8;
        break;
    case 8:
        d->pf = PF_A8R8G8B8;
        break;
    case 9:
        d->pf = PF_Y8;
        break;
    case 0xa:
        d->pf = PF_G8B8;
        break;
    }
    if (!d->pf || ((rt >> 8) & 0xf) != 1) {
        if (gr_warn_once(c, WARN_RT)) {
            qemu_log_mask(LOG_UNIMP, "nv18: celsius render target format "
                          "0x%x\n", rt);
        }
        return false;
    }
    if (!gr_surface(g, s->dma_color, M(0x210), d->pf, M(0x20c) & 0xffff,
                    &d->sf)) {
        return false;
    }
    d->x0 = M(0x200) & 0xffff;
    d->y0 = M(0x204) & 0xffff;
    d->x1 = d->x0 + (M(0x200) >> 16);
    d->y1 = d->y0 + (M(0x204) >> 16);
    for (int i = 0; i < 2; i++) {
        tex_setup(g, c, s, i, &d->tex[i]);
    }
    d->flat = M(0x37c) == 0x1d00;
    if ((M(0x30c) & 1) && gr_warn_once(c, WARN_DEPTH)) {
        qemu_log_mask(LOG_UNIMP, "nv18: celsius depth test not drawn\n");
    }
    if ((M(0x32c) & 1) && gr_warn_once(c, WARN_STENCIL)) {
        qemu_log_mask(LOG_UNIMP, "nv18: celsius stencil test not drawn\n");
    }
    if ((M(0x308) & 1) && gr_warn_once(c, WARN_CULL)) {
        qemu_log_mask(LOG_UNIMP, "nv18: celsius face culling ignored\n");
    }
    if ((M(0xd40) & 1) && gr_warn_once(c, WARN_LOGIC)) {
        qemu_log_mask(LOG_UNIMP, "nv18: celsius logic op ignored\n");
    }
    if ((M(0x314) & 1) && gr_warn_once(c, WARN_LIGHTING)) {
        qemu_log_mask(LOG_UNIMP, "nv18: celsius lighting ignored\n");
    }
    if ((M(0x2a4) & 1) && gr_warn_once(c, WARN_FOG)) {
        qemu_log_mask(LOG_UNIMP, "nv18: celsius fog ignored\n");
    }
    if ((M(0x3e0) & 1 || M(0x3e4) & 1 || M(0x3c0) || M(0x3c4) ||
         M(0x3d0) || M(0x3d4)) && gr_warn_once(c, WARN_TEXMAT)) {
        qemu_log_mask(LOG_UNIMP, "nv18: celsius texture matrix/texgen "
                      "ignored\n");
    }
    return true;
}

static void draw_batch(NV18Gr *g, GrCtx *c, NV18Celsius *s)
{
    Vtx *v = s->v;
    unsigned n = s->nv;
    DrawState d;

    if (!n || !draw_setup(g, c, s, &d)) {
        return;
    }
    switch (s->prim) {
    case PRIM_TRIANGLES:
        for (unsigned i = 0; i + 3 <= n; i += 3) {
            draw_tri(s, &d, &v[i], &v[i + 1], &v[i + 2], &v[i + 2]);
        }
        break;
    case PRIM_TRIANGLE_STRIP:
        for (unsigned i = 0; i + 3 <= n; i++) {
            if (i & 1) {
                draw_tri(s, &d, &v[i + 1], &v[i], &v[i + 2], &v[i + 2]);
            } else {
                draw_tri(s, &d, &v[i], &v[i + 1], &v[i + 2], &v[i + 2]);
            }
        }
        break;
    case PRIM_TRIANGLE_FAN:
    case PRIM_POLYGON:
        for (unsigned i = 1; i + 2 <= n; i++) {
            draw_tri(s, &d, &v[0], &v[i], &v[i + 1],
                     s->prim == PRIM_POLYGON ? &v[0] : &v[i + 1]);
        }
        break;
    case PRIM_QUADS:
        for (unsigned i = 0; i + 4 <= n; i += 4) {
            draw_tri(s, &d, &v[i], &v[i + 1], &v[i + 2], &v[i + 3]);
            draw_tri(s, &d, &v[i], &v[i + 2], &v[i + 3], &v[i + 3]);
        }
        break;
    case PRIM_QUAD_STRIP:
        for (unsigned i = 0; i + 4 <= n; i += 2) {
            draw_tri(s, &d, &v[i], &v[i + 1], &v[i + 3], &v[i + 3]);
            draw_tri(s, &d, &v[i], &v[i + 3], &v[i + 2], &v[i + 3]);
        }
        break;
    default:
        if (gr_warn_once(c, WARN_PRIM)) {
            qemu_log_mask(LOG_UNIMP, "nv18: celsius primitive %u not "
                          "drawn\n", s->prim);
        }
        break;
    }
    gr_flush(g, &d.sf);
}

static unsigned attr_words(uint32_t fmt)
{
    unsigned fields = (fmt >> 4) & 0xf;

    switch (fmt & 0xf) {
    case 2:
        return fields;
    case 1:
        return (fields + 1) / 2;
    case 0:
    case 4:
        return fields ? 1 : 0;
    }
    return 0;
}

static void decode_attr(GrCtx *c, uint32_t fmt, const uint8_t *p,
                        float out[4])
{
    unsigned fields = (fmt >> 4) & 0xf;

    for (unsigned k = 0; k < fields && k < 4; k++) {
        switch (fmt & 0xf) {
        case 2:
            out[k] = f32(ldl_le_p(p + k * 4));
            break;
        case 1:
            out[k] = (int16_t)lduw_le_p(p + k * 2) / 32767.0f;
            break;
        case 0:
            out[k] = p[(k < 3 ? 2 - k : 3)] / 255.0f;
            break;
        case 4:
            out[k] = p[k] / 255.0f;
            break;
        default:
            if (gr_warn_once(c, WARN_VTXTYPE)) {
                qemu_log_mask(LOG_UNIMP, "nv18: celsius vertex type %u\n",
                              fmt & 0xf);
            }
            return;
        }
    }
}

static void attr_defaults(uint32_t fmt, float out[4])
{
    for (unsigned k = (fmt >> 4) & 0xf; k < 4; k++) {
        out[k] = k == 3 ? 1 : 0;
    }
}

static void inline_word(GrCtx *c, NV18Celsius *s, uint32_t val)
{
    unsigned total = 0;
    float pos[4] = { 0, 0, 0, 1 };
    uint8_t buf[VTX_WORDS * 4];
    unsigned off = 0;

    for (unsigned i = 0; i < NR_ATTR; i++) {
        total += attr_words(M(0xd04 + inline_order[i] * 8));
    }
    if (!total || total > VTX_WORDS) {
        return;
    }
    s->words[s->nwords++] = val;
    if (s->nwords < total) {
        return;
    }
    s->nwords = 0;
    for (unsigned i = 0; i < total; i++) {
        stl_le_p(buf + i * 4, s->words[i]);
    }
    for (unsigned i = 0; i < NR_ATTR; i++) {
        unsigned a = inline_order[i];
        uint32_t fmt = M(0xd04 + a * 8);
        unsigned n = attr_words(fmt);

        if (!n) {
            continue;
        }
        if (a == A_POS) {
            decode_attr(c, fmt, buf + off, pos);
            attr_defaults(fmt, pos);
        } else {
            decode_attr(c, fmt, buf + off, s->cur[a]);
            attr_defaults(fmt, s->cur[a]);
        }
        off += n * 4;
    }
    emit(s, pos);
}

static void vtxbuf_vertex(NV18Gr *g, GrCtx *c, NV18Celsius *s, uint32_t idx)
{
    float pos[4] = { 0, 0, 0, 1 };
    uint8_t buf[16];

    for (unsigned a = 0; a < NR_ATTR; a++) {
        uint32_t fmt = M(0xd04 + a * 8);
        unsigned stride = (fmt >> 8) & 0xff, n = attr_words(fmt);

        if (!n) {
            continue;
        }
        if (!nv18_dma_rw(g->nv, s->dma_vtx, M(0xd00 + a * 8) + idx * stride,
                         buf, n * 4, false)) {
            if (gr_warn_once(c, WARN_VTXBUF)) {
                qemu_log_mask(LOG_UNIMP, "nv18: celsius vertex buffer read "
                              "fault\n");
            }
            return;
        }
        decode_attr(c, fmt, buf, a == A_POS ? pos : s->cur[a]);
        attr_defaults(fmt, a == A_POS ? pos : s->cur[a]);
    }
    emit(s, pos);
}

static void begin_end(NV18Gr *g, GrCtx *c, NV18Celsius *s, uint32_t val)
{
    if (val) {
        s->prim = val;
        s->nv = 0;
        s->nwords = 0;
    } else {
        draw_batch(g, c, s);
        s->prim = 0;
        s->nv = 0;
    }
}

static void set_cur(NV18Celsius *s, unsigned a, unsigned k, float v)
{
    s->cur[a][k] = v;
}

static void immediate(NV18Celsius *s, uint32_t mthd, uint32_t val)
{
    float pos[4];

    switch (mthd) {
    case 0xc00 ... 0xc08:
        if (mthd == 0xc08) {
            pos[0] = MF(0xc00);
            pos[1] = MF(0xc04);
            pos[2] = f32(val);
            pos[3] = 1;
            emit(s, pos);
        }
        break;
    case 0xc18 ... 0xc24:
        if (mthd == 0xc24) {
            pos[0] = MF(0xc18);
            pos[1] = MF(0xc1c);
            pos[2] = MF(0xc20);
            pos[3] = f32(val);
            emit(s, pos);
        }
        break;
    case 0xc2c:
        pos[0] = (int16_t)M(0xc28);
        pos[1] = (int16_t)(M(0xc28) >> 16);
        pos[2] = (int32_t)val;
        pos[3] = 1;
        emit(s, pos);
        break;
    case 0xc30 ... 0xc38:
        set_cur(s, A_NOR, (mthd - 0xc30) / 4, f32(val));
        break;
    case 0xc50 ... 0xc5c:
        set_cur(s, A_COL0, (mthd - 0xc50) / 4, f32(val));
        break;
    case 0xc60 ... 0xc68:
        set_cur(s, A_COL0, (mthd - 0xc60) / 4, f32(val));
        set_cur(s, A_COL0, 3, 1);
        break;
    case 0xc6c:
        unpack_abgr(val, s->cur[A_COL0]);
        break;
    case 0xc80 ... 0xc88:
        set_cur(s, A_COL1, (mthd - 0xc80) / 4, f32(val));
        break;
    case 0xc8c:
        unpack_abgr(val | 0xff000000, s->cur[A_COL1]);
        break;
    case 0xc90:
    case 0xc94:
        set_cur(s, A_TEX0, (mthd - 0xc90) / 4, f32(val));
        set_cur(s, A_TEX0, 2, 0);
        set_cur(s, A_TEX0, 3, 1);
        break;
    case 0xc98:
    case 0xcc0:
        set_cur(s, mthd == 0xc98 ? A_TEX0 : A_TEX1, 0, (int16_t)val);
        set_cur(s, mthd == 0xc98 ? A_TEX0 : A_TEX1, 1, (int16_t)(val >> 16));
        set_cur(s, mthd == 0xc98 ? A_TEX0 : A_TEX1, 2, 0);
        set_cur(s, mthd == 0xc98 ? A_TEX0 : A_TEX1, 3, 1);
        break;
    case 0xca0 ... 0xcac:
        set_cur(s, A_TEX0, (mthd - 0xca0) / 4, f32(val));
        break;
    case 0xcb0:
    case 0xcb4:
    case 0xcd8:
    case 0xcdc:
        set_cur(s, mthd < 0xcd8 ? A_TEX0 : A_TEX1, (mthd & 4) ? 2 : 0,
                (int16_t)val);
        set_cur(s, mthd < 0xcd8 ? A_TEX0 : A_TEX1, (mthd & 4) ? 3 : 1,
                (int16_t)(val >> 16));
        break;
    case 0xcb8:
    case 0xcbc:
        set_cur(s, A_TEX1, (mthd - 0xcb8) / 4, f32(val));
        set_cur(s, A_TEX1, 2, 0);
        set_cur(s, A_TEX1, 3, 1);
        break;
    case 0xcc8 ... 0xcd4:
        set_cur(s, A_TEX1, (mthd - 0xcc8) / 4, f32(val));
        break;
    case 0xce0:
        set_cur(s, A_FOG, 0, f32(val));
        break;
    case 0xce4:
        set_cur(s, A_WGH, 0, f32(val));
        break;
    }
}

static NV18Celsius *celsius_new(void)
{
    NV18Celsius *s = g_new0(NV18Celsius, 1);

    for (int a = 0; a < NR_ATTR; a++) {
        s->cur[a][3] = 1;
    }
    s->cur[A_COL0][0] = 1;
    M(0x358) = 0x01010101;
    M(0x350) = 0x8006;
    M(0x344) = 1;
    return s;
}

void nv18_celsius_method(NV18Gr *g, unsigned chid, GrCtx *c,
                         uint32_t mthd, uint32_t val)
{
    NV18Celsius *s = c->cel;

    if (!s) {
        s = c->cel = celsius_new();
    }
    if (mthd >= 0x1800 && mthd < 0x2000) {
        inline_word(c, s, val);
        return;
    }
    if (mthd >= 0x2000) {
        return;
    }
    s->m[mthd / 4] = val;
    switch (mthd) {
    case 0x184:
    case 0x188:
        s->dma_tex[(mthd - 0x184) / 4] = nv18_obj_inst(g->nv, chid, val);
        return;
    case 0x18c:
        s->dma_vtx = nv18_obj_inst(g->nv, chid, val);
        return;
    case 0x194:
        s->dma_color = nv18_obj_inst(g->nv, chid, val);
        return;
    case 0xdfc:
    case 0x13fc:
        begin_end(g, c, s, val);
        return;
    case 0xe00 ... 0x10fc:
        vtxbuf_vertex(g, c, s, val & 0xffff);
        vtxbuf_vertex(g, c, s, val >> 16);
        return;
    case 0x1100 ... 0x13f8:
        vtxbuf_vertex(g, c, s, val);
        return;
    case 0x1400 ... 0x17fc:
        for (uint32_t i = 0; i <= val >> 24; i++) {
            vtxbuf_vertex(g, c, s, (val & 0xffff) + i);
        }
        return;
    }
    if (mthd >= 0xc00 && mthd < 0xd00) {
        immediate(s, mthd, val);
    }
}
