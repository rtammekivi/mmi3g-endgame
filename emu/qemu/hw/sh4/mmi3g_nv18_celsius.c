/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include <math.h>
#include "mmi3g_nv18_gr.h"

#define NR_MTHDS (0x2000 / 4)
#define MAX_VERTS 65536
#define CHUNK 64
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

enum {
    K_PERSP,
    K_AFFINE,
    K_TEX0,
    K_OVER,
    K_YUV,
    K_LUMA,
    K_CHROMA,
    K_GLYPH,
    K_IMAGE,
    K_SOLID,
};

typedef float V4 __attribute__((vector_size(16)));
typedef int32_t V4i __attribute__((vector_size(16)));
typedef uint8_t V4b __attribute__((vector_size(4)));

typedef struct {
    float x, y, z, rw;
    float a[NR_ATTR][4];
} Vtx;

typedef struct {
    bool on, rect;
    Surface sf;
    unsigned pf, w, h, wrap_s, wrap_t;
    bool linear, direct;
} TexUnit;

typedef struct {
    uint8_t var, alpha, map;
} RcIn;

typedef struct {
    RcIn in[2][4];
    uint8_t out[2][3];
    bool dot_ab, dot_cd, mux[2];
    float bias[2], scale[2];
} RcStage;

typedef struct {
    Surface sf;
    unsigned pf;
    int x0, y0, x1, y1;
    TexUnit tex[2];
    bool flat;
    float cst[3][4];
    unsigned stages;
    RcStage st[2];
    RcIn fin[7];
    bool alpha_test, blend, load_old;
    uint32_t alpha_func, alpha_ref, bf_src, bf_dst, beq, keep;
    float bcol[4];
    uint8_t *rec;
    int rx0, ry0, rw;
    unsigned kern;
} DrawState;

#define NR_MEMO 32

typedef struct {
    const uint8_t *p;
    size_t len, step, rows;
} Span;

typedef struct {
    DrawState d;
    unsigned prim, nv;
    Vtx *v;
    Span span[3];
    uint8_t *data[3], *mask;
    bool full;
    uint64_t used;
} Memo;

struct NV18Celsius {
    uint32_t m[NR_MTHDS];
    Memo memo[NR_MEMO];
    uint64_t draws;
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

static float unorm8[256];
static bool unorm8_exact;

static void unpack_argb(uint32_t c, float out[4])
{
    out[0] = unorm8[(c >> 16) & 0xff];
    out[1] = unorm8[(c >> 8) & 0xff];
    out[2] = unorm8[c & 0xff];
    out[3] = unorm8[c >> 24];
}

static void unpack_abgr(uint32_t c, float out[4])
{
    out[0] = unorm8[c & 0xff];
    out[1] = unorm8[(c >> 8) & 0xff];
    out[2] = unorm8[(c >> 16) & 0xff];
    out[3] = unorm8[c >> 24];
}

static uint32_t unorm_round(float c)
{
    float v = clampf(c, 0, 1) * 255.0f;

    return v == v ? (uint32_t)((v + 8388608.0f) - 8388608.0f) : 0;
}

static uint32_t pack_argb(const float c[4])
{
    return unorm_round(c[0]) << 16 | unorm_round(c[1]) << 8 |
           unorm_round(c[2]) | unorm_round(c[3]) << 24;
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
    t->direct = t->on && !t->sf.swizzled &&
                (uint64_t)(t->h - 1) * t->sf.pitch +
                (uint64_t)t->w * t->sf.bpp <= t->sf.len &&
                (t->pf != PF_UYVY || !(t->w & 1));
    return t->on;
}

static int wrap(int i, unsigned n, unsigned mode)
{
    if (i >= 0 && i < (int)n) {
        return i;
    }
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

static int ifloor(float f)
{
    int i = (int)f;

    return f < i && i != INT_MIN ? i - 1 : i;
}

static const uint8_t *tex_px(TexUnit *t, int x, int y)
{
    uint64_t off;

    if (t->sf.swizzled) {
        return gr_px(&t->sf, x, y, false);
    }
    off = (uint64_t)y * t->sf.pitch + (uint64_t)x * t->sf.bpp;
    return off + t->sf.bpp <= t->sf.len ? t->sf.base + off : NULL;
}

static uint32_t tex_load(unsigned pf, const uint8_t *p)
{
    switch (pf) {
    case PF_I8:
        return *p * 0x01010101u;
    case PF_A8R8G8B8:
        return ldl_le_p(p);
    case PF_B8G8:
        return 0xff000000u | p[0] << 8 | p[1];
    }
    return pf_load(pf, p);
}

static inline QEMU_ALWAYS_INLINE uint32_t texel(TexUnit *t, int x, int y)
{
    int wx, wy;
    const uint8_t *p;

    if (t->direct && (unsigned)x < t->w && (unsigned)y < t->h) {
        p = t->sf.base + (size_t)y * t->sf.pitch;
        if (t->pf == PF_UYVY) {
            return pf_load_yuv422(t->pf, p + (size_t)(x & ~1) * t->sf.bpp,
                                  x & 1);
        }
        return tex_load(t->pf, p + (size_t)x * t->sf.bpp);
    }
    wx = (unsigned)x < t->w ? x : wrap(x, t->w, t->wrap_s);
    wy = (unsigned)y < t->h ? y : wrap(y, t->h, t->wrap_t);
    if (t->pf == PF_UYVY) {
        p = tex_px(t, wx & ~1, wy);
        return p && tex_px(t, wx | 1, wy) ?
               pf_load_yuv422(t->pf, p, wx & 1) : 0;
    }
    p = tex_px(t, wx, wy);
    return p ? tex_load(t->pf, p) : 0;
}

static inline QEMU_ALWAYS_INLINE void tex_sample(TexUnit *t, float u,
                                                 float v, float out[4])
{
    if (!t->on) {
        memset(out, 0, 4 * sizeof(float));
        return;
    }
    if (t->linear) {
        float fu = u - 0.5f, fv = v - 0.5f;
        int iu = ifloor(fu), iv = ifloor(fv);
        float au = fu - iu, av = fv - iv;
        float c00[4], c10[4], c01[4], c11[4];

        if (t->pf == PF_I8) {
            float a00 = unorm8[texel(t, iu, iv) & 0xff];
            float a10 = unorm8[texel(t, iu + 1, iv) & 0xff];
            float a01 = unorm8[texel(t, iu, iv + 1) & 0xff];
            float a11 = unorm8[texel(t, iu + 1, iv + 1) & 0xff];

            out[0] = (a00 * (1 - au) + a10 * au) * (1 - av) +
                     (a01 * (1 - au) + a11 * au) * av;
            out[1] = out[2] = out[3] = out[0];
            return;
        }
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
    unpack_argb(texel(t, ifloor(u), ifloor(v)), out);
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

static RcIn rc_decode(unsigned in, unsigned mask)
{
    return (RcIn) {
        .var = in & 0xf,
        .alpha = (in >> 4) & 1,
        .map = ((in >> 5) & 7) & mask,
    };
}

static float rc_in(float (*reg)[4], const RcIn *in, unsigned k)
{
    return map_in(reg[in->var][in->alpha ? 3 : k], in->map);
}

static void rc_setup(NV18Celsius *s, RcStage *r, unsigned st)
{
    static const float scale[4] = { 1, 2, 4, 0.5f };

    for (int p = 0; p < 2; p++) {
        uint32_t in = M((p ? 0x260 : 0x268) + st * 4);
        uint32_t out = M((p ? 0x278 : 0x280) + st * 4);

        for (int i = 0; i < 4; i++) {
            r->in[p][i] = rc_decode(in >> (24 - 8 * i), 7);
        }
        r->out[p][0] = out & 0xf;
        r->out[p][1] = (out >> 4) & 0xf;
        r->out[p][2] = (out >> 8) & 0xf;
        r->mux[p] = out & 0x4000;
        r->bias[p] = (out & 0x8000) ? -0.5f : 0;
        r->scale[p] = scale[(out >> 16) & 3];
        if (!p) {
            r->dot_ab = out & 0x2000;
            r->dot_cd = out & 0x1000;
        }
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

static void rc_stage(const RcStage *r, float (*reg)[4])
{
    float a[4], b[4], c[4], d[4], ab[4], cd[4], sum[4];
    bool mux_cd = reg[V_SPARE0][3] >= 0.5f;

    for (int k = 0; k < 4; k++) {
        const RcIn *in = r->in[k == 3];
        unsigned kk = k == 3 ? 2 : k;

        a[k] = rc_in(reg, &in[0], kk);
        b[k] = rc_in(reg, &in[1], kk);
        c[k] = rc_in(reg, &in[2], kk);
        d[k] = rc_in(reg, &in[3], kk);
    }
    for (int k = 0; k < 4; k++) {
        ab[k] = a[k] * b[k];
        cd[k] = c[k] * d[k];
    }
    if (r->dot_ab) {
        ab[0] = ab[1] = ab[2] = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    }
    if (r->dot_cd) {
        cd[0] = cd[1] = cd[2] = c[0] * d[0] + c[1] * d[1] + c[2] * d[2];
    }
    for (int k = 0; k < 4; k++) {
        int p = k == 3;
        float bias = r->bias[p], sc = r->scale[p];

        sum[k] = r->mux[p] ? (mux_cd ? cd[k] : ab[k]) : ab[k] + cd[k];
        ab[k] = (ab[k] + bias) * sc;
        cd[k] = (cd[k] + bias) * sc;
        sum[k] = (sum[k] + bias) * sc;
    }
    for (int p = 0; p < 2; p++) {
        rc_store(reg, r->out[p][0], cd, p);
        rc_store(reg, r->out[p][1], ab, p);
        rc_store(reg, r->out[p][2], sum, p);
    }
}

static void combine(const DrawState *d, float (*reg)[4], float out[4])
{
    const RcIn *f = d->fin;

    reg[V_SPARE0][3] = reg[V_TEX0][3];
    for (unsigned st = 0; st < d->stages; st++) {
        rc_stage(&d->st[st], reg);
    }
    for (int k = 0; k < 3; k++) {
        reg[V_SPARE0_PLUS_SECONDARY][k] = clampf(reg[V_SPARE0][k] +
                                                 reg[V_SECONDARY][k], 0, 1);
    }
    for (int k = 0; k < 3; k++) {
        reg[V_E_TIMES_F][k] = rc_in(reg, &f[4], k) * rc_in(reg, &f[5], k);
    }
    for (int k = 0; k < 3; k++) {
        float a = rc_in(reg, &f[0], k), b = rc_in(reg, &f[1], k);
        float c = rc_in(reg, &f[2], k), dd = rc_in(reg, &f[3], k);

        out[k] = clampf(a * b + (1 - a) * c + dd, 0, 1);
    }
    out[3] = clampf(rc_in(reg, &f[6], 2), 0, 1);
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

static float blend_factor(const DrawState *d, uint32_t f, const float src[4],
                          const float dst[4], int k)
{
    const float *bc = d->bcol;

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

static void do_blend(const DrawState *d, float src[4], const float dst[4])
{
    float o[4];

    for (int k = 0; k < 4; k++) {
        float fs = blend_factor(d, d->bf_src, src, dst, k);
        float fd = blend_factor(d, d->bf_dst, src, dst, k);

        switch (d->beq) {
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

static void store_px(unsigned pf, uint8_t *p, uint32_t c)
{
    uint32_t r = (c >> 16) & 0xff, g = (c >> 8) & 0xff, b = c & 0xff;

    switch (pf) {
    case PF_A8R8G8B8:
        stl_le_p(p, c);
        break;
    case PF_Y8:
        *p = (r * 77 + g * 150 + b * 29) >> 8;
        break;
    case PF_G8B8:
        p[0] = b;
        p[1] = g;
        break;
    default:
        pf_store(pf, p, c);
        break;
    }
}

static void put_col(DrawState *d, uint8_t *p, float col[4], int x, int y)
{
    float dst[4];
    uint32_t old = 0, px;

    if (d->alpha_test &&
        !compare(d->alpha_func, lrintf(col[3] * 255), d->alpha_ref)) {
        return;
    }
    if (d->load_old) {
        old = pf_load(d->pf, p);
    }
    if (d->blend) {
        unpack_argb(old, dst);
        do_blend(d, col, dst);
    }
    px = pack_argb(col);
    if (d->keep) {
        px = (px & ~d->keep) | (old & d->keep);
    }
    store_px(d->pf, p, px);
    if (d->rec) {
        d->rec[(y - d->ry0) * d->rw + x - d->rx0] = 1;
    }
}

static void shade_col(DrawState *d, const Vtx *in, float col[4])
{
    float reg[NR_VARS][4] = { { 0 } };

    memcpy(reg[V_CONST0], d->cst, sizeof(d->cst));
    memcpy(reg[V_PRIMARY], in->a[A_COL0], sizeof(reg[0]));
    memcpy(reg[V_SECONDARY], in->a[A_COL1], sizeof(reg[0]));
    for (int i = 0; i < 2; i++) {
        const float *tc = in->a[A_TEX0 + i];
        float q;

        if (!d->tex[i].on) {
            continue;
        }
        q = tc[3] ? tc[3] : 1;
        tex_sample(&d->tex[i], tc[0] / q * (d->tex[i].rect ? 1 : d->tex[i].w),
                   tc[1] / q * (d->tex[i].rect ? 1 : d->tex[i].h),
                   reg[V_TEX0 + i]);
    }
    combine(d, reg, col);
}

static void shade(DrawState *d, const Vtx *in, int x, int y)
{
    float col[4];
    uint8_t *p = gr_px(&d->sf, x, y, true);

    if (p) {
        shade_col(d, in, col);
        put_col(d, p, col, x, y);
    }
}

static inline V4 v4_unpack(uint32_t c)
{
    V4b b;

    memcpy(&b, &c, 4);
    return __builtin_convertvector(b, V4) / 255.0f;
}

static inline V4 v4_clamp01(V4 v)
{
    V4i pos = v > 0, big = v >= 1, one = (V4i) (V4) { 1, 1, 1, 1 };

    return (V4) (((V4i) v & pos & ~big) | (one & big));
}

static inline uint32_t v4_pack(V4 v)
{
    V4b b = __builtin_convertvector(
        __builtin_convertvector((v4_clamp01(v) * 255.0f + 8388608.0f) -
                                8388608.0f, V4i), V4b);
    uint32_t c;

    memcpy(&c, &b, 4);
    return c;
}

static bool tint_blend(const DrawState *d)
{
    return d->pf == PF_A8R8G8B8 && d->blend && d->bf_src == 1 &&
           d->bf_dst == 0x303 && d->beq != 0x8007 && d->beq != 0x8008 &&
           d->beq != 0x800a && d->beq != 0x800b && !d->alpha_test &&
           !d->keep && unorm8_exact;
}

/* Premultiplied tint of a texture (its alpha only for a glyph), over dst */
static void tint_row(const DrawState *d, uint8_t *p, const uint32_t *tx,
                     unsigned n, const float col[4])
{
    const float *c0 = d->cst[0];
    float a = col[3];
    V4 tint = { col[2] * a, col[1] * a, col[0] * a, a };
    V4 c = { c0[2], c0[1], c0[0], 1 };
    bool glyph = d->kern == K_GLYPH;

    for (unsigned i = 0; i < n; i++, p += 4) {
        float ta = unorm8[tx[i] >> 24];
        V4 src;

        if (!ta) {
            continue;
        }
        if (glyph) {
            src = tint * (c * (V4) { ta, ta, ta, ta });
        } else {
            src = v4_unpack(tx[i] | 0xff000000) * (V4) { ta, ta, ta, ta };
            src = tint * src;
        }
        if (src[3] != 1) {
            src += v4_unpack(ldl_le_p(p)) * (1 - src[3]);
        }
        stl_le_p(p, v4_pack(src));
    }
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

static void draw_tri(DrawState *d, const Vtx *v0, const Vtx *v1,
                     const Vtx *v2, const Vtx *pv)
{
    float area = edge(v0, v1, v2->x, v2->y);
    bool ccw = area > 0;
    int bx0, by0, bx1, by1;
    bool tl[3];
    unsigned attrs[4], na = 0;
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
    attrs[na++] = A_COL0;
    attrs[na++] = A_COL1;
    for (int i = 0; i < 2; i++) {
        if (d->tex[i].on) {
            attrs[na++] = A_TEX0 + i;
        }
    }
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
            for (unsigned i = 0; i < na; i++) {
                unsigned a = attrs[i];
                bool flat = d->flat && (a == A_COL0 || a == A_COL1);

                for (int k = 0; k < 4; k++) {
                    f.a[a][k] = flat ? pv->a[a][k] :
                                (w0 * v0->a[a][k] * v0->rw +
                                 w1 * v1->a[a][k] * v1->rw +
                                 w2 * v2->a[a][k] * v2->rw) / rw;
                }
            }
            shade(d, &f, x, y);
        }
    }
}

#define LUMA_CACHE 4096

static struct {
    float c0[4];
    uint32_t key[LUMA_CACHE], px[LUMA_CACHE];
} luma;

static void luma_col(const float c0[4], const float t0[4], float col[4])
{
    float s0 = c0[0] * t0[0] + c0[1] * t0[1] + c0[2] * t0[2];

    col[0] = col[1] = col[2] = clampf(clampf(s0, -1, 1), 0, 1);
    col[3] = 0;
}

static bool luma_cached(const DrawState *d)
{
    if (d->kern != K_LUMA || !d->tex[0].on || d->tex[0].linear ||
        d->tex[0].pf != PF_UYVY || d->alpha_test || d->load_old) {
        return false;
    }
    if (memcmp(luma.c0, d->cst[0], sizeof(luma.c0))) {
        memcpy(luma.c0, d->cst[0], sizeof(luma.c0));
        memset(luma.key, 0, sizeof(luma.key));
    }
    return true;
}

static uint32_t luma_px(uint32_t tx)
{
    unsigned h = (tx ^ tx >> 11 ^ tx >> 22) & (LUMA_CACHE - 1);
    float t0[4], col[4];

    if (luma.key[h] != tx || !tx) {
        unpack_argb(tx, t0);
        luma_col(luma.c0, t0, col);
        luma.key[h] = tx;
        luma.px[h] = pack_argb(col);
    }
    return luma.px[h];
}

static inline QEMU_ALWAYS_INLINE void kern_col(DrawState *d,
                                               const float tc[2][2],
                                               float col[4])
{
    const float *c0 = d->cst[0], *c1 = d->cst[1];
    float t0[4], t1[4], s0, s1, om;

    tex_sample(&d->tex[0], tc[0][0], tc[0][1], t0);
    switch (d->kern) {
    case K_TEX0:
        for (int k = 0; k < 4; k++) {
            col[k] = clampf(t0[k], 0, 1);
        }
        break;
    case K_OVER:
        tex_sample(&d->tex[1], tc[1][0], tc[1][1], t1);
        om = 1 - clampf(clampf(t0[3] * c0[3], -1, 1), 0, 1);
        for (int k = 0; k < 4; k++) {
            col[k] = clampf(clampf(t0[k] + t1[k] * om, -1, 1), 0, 1);
        }
        break;
    case K_YUV:
        tex_sample(&d->tex[1], tc[1][0], tc[1][1], t1);
        for (int k = 0; k < 3; k++) {
            col[k] = clampf(clampf(c0[k] * t0[k] + c1[k] * t1[k], -1, 1),
                            0, 1);
        }
        col[3] = 1;
        break;
    case K_LUMA:
        luma_col(c0, t0, col);
        break;
    case K_CHROMA:
        s0 = MAX(clampf(c0[0] * t0[0] + c0[1] * t0[1] + c0[2] * t0[2], -1, 1),
                 0.0f);
        s1 = MAX(clampf(c1[0] * t0[0] + c1[1] * t0[1] + c1[2] * t0[2], -1, 1),
                 0.0f);
        for (int k = 0; k < 3; k++) {
            col[k] = clampf(c0[k] * s1 + (1 - c0[k]) * s0 + 0.0f, 0, 1);
        }
        col[3] = 0;
        break;
    }
}

static bool tex0_raw(const DrawState *d)
{
    return d->kern == K_TEX0 && d->tex[0].on && !d->tex[0].linear &&
           unorm8_exact && !d->blend && !d->alpha_test && !d->keep;
}

static bool over_cut(const DrawState *d)
{
    return d->kern == K_OVER && d->tex[0].on && d->tex[1].on &&
           !d->tex[0].linear && !d->tex[1].linear &&
           d->cst[0][3] == 1.0f && unorm8_exact && !d->alpha_test &&
           !d->load_old;
}

static uint32_t over_px(uint32_t t0, uint32_t t1)
{
    V4 a = v4_unpack(t0);

    return v4_pack(a + v4_unpack(t1) * (1 - a[3]));
}

typedef struct {
    float ax, dy, area;
    bool tl;
} EdgeRow;

static bool edge_pass(const EdgeRow *e, float r, int x)
{
    float w = (r - e->dy * ((x + 0.5f) - e->ax)) / e->area;

    return !(w < 0) && !(w == 0 && !e->tl);
}

static void edge_span(const EdgeRow *e, float r, int *x0, int *x1)
{
    bool up = (e->dy < 0) == (e->area > 0);
    int lo = *x0, hi = *x1;

    if (lo >= hi) {
        return;
    }
    if (e->dy == 0) {
        if (!edge_pass(e, r, lo)) {
            *x1 = lo;
        }
        return;
    }
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;

        if (edge_pass(e, r, mid) == up) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    if (up) {
        *x0 = lo;
    } else {
        *x1 = lo;
    }
}

typedef struct {
    EdgeRow er[3];
    float r[3], area;
} RowSetup;

static void tex_coords(const RowSetup *w, const TexUnit *t, unsigned a,
                       const Vtx *const v[3], int x, unsigned n, float *u,
                       float *tv)
{
    V4i xi = { x, x + 1, x + 2, x + 3 };
    float su = t->rect ? 1 : t->w, sv = t->rect ? 1 : t->h;

    for (unsigned i = 0; i < n; i += 4, xi += 4) {
        V4 px = __builtin_convertvector(xi, V4) + 0.5f;
        V4 w0 = (w->r[0] - w->er[0].dy * (px - w->er[0].ax)) / w->area;
        V4 w1 = (w->r[1] - w->er[1].dy * (px - w->er[1].ax)) / w->area;
        V4 w2 = (w->r[2] - w->er[2].dy * (px - w->er[2].ax)) / w->area;
        V4 rw = w0 + w1 + w2;
        V4 cu = (w0 * v[0]->a[a][0] + w1 * v[1]->a[a][0] +
                 w2 * v[2]->a[a][0]) / rw * su;
        V4 cv = (w0 * v[0]->a[a][1] + w1 * v[1]->a[a][1] +
                 w2 * v[2]->a[a][1]) / rw * sv;

        memcpy(u + i, &cu, sizeof(cu));
        memcpy(tv + i, &cv, sizeof(cv));
    }
}

static void near_row(TexUnit *t, const float *u, const float *v, unsigned n,
                     uint32_t *out)
{
    if (t->direct && t->pf == PF_A8R8G8B8) {
        for (unsigned i = 0; i < n; i++) {
            int x = ifloor(u[i]), y = ifloor(v[i]);

            if ((unsigned)x < t->w && (unsigned)y < t->h) {
                out[i] = ldl_le_p(t->sf.base + (size_t)y * t->sf.pitch +
                                  (size_t)x * 4);
            } else {
                out[i] = texel(t, x, y);
            }
        }
        return;
    }
    for (unsigned i = 0; i < n; i++) {
        out[i] = texel(t, ifloor(u[i]), ifloor(v[i]));
    }
}

static void draw_tri_affine(DrawState *d, const Vtx *v0, const Vtx *v1,
                            const Vtx *v2, const Vtx *pv)
{
    const Vtx *e[3][2] = { { v1, v2 }, { v2, v0 }, { v0, v1 } };
    const Vtx *const v[3] = { v0, v1, v2 };
    float area = edge(v0, v1, v2->x, v2->y);
    bool ccw = area > 0, raw = tex0_raw(d), lc = luma_cached(d);
    bool plain = !d->alpha_test && !d->load_old, over = over_cut(d);
    bool tint = d->kern == K_GLYPH || d->kern == K_IMAGE;
    float ay[3], dx[3];
    int bx0, by0, bx1, by1;
    unsigned attrs[4], na = 0, bpp = d->sf.bpp;
    unsigned ntex = d->kern == K_OVER || d->kern == K_YUV ? 2 : 1;
    RowSetup w = { .area = area };
    float solid[4];
    Vtx f;

    if (area == 0 || !isfinite(area)) {
        return;
    }
    bx0 = MAX(d->x0, (int)floorf(MIN(v0->x, MIN(v1->x, v2->x))));
    by0 = MAX(d->y0, (int)floorf(MIN(v0->y, MIN(v1->y, v2->y))));
    bx1 = MIN(d->x1, (int)ceilf(MAX(v0->x, MAX(v1->x, v2->x))));
    by1 = MIN(d->y1, (int)ceilf(MAX(v0->y, MAX(v1->y, v2->y))));
    for (int i = 0; i < 3; i++) {
        ay[i] = e[i][0]->y;
        dx[i] = e[i][1]->x - e[i][0]->x;
        w.er[i] = (EdgeRow) { e[i][0]->x, e[i][1]->y - e[i][0]->y, area,
                              top_left(e[i][0], e[i][1], ccw) };
    }
    attrs[na++] = A_COL0;
    attrs[na++] = A_COL1;
    for (int i = 0; i < 2; i++) {
        if (d->tex[i].on) {
            attrs[na++] = A_TEX0 + i;
        }
    }
    if (d->kern == K_SOLID) {
        shade_col(d, pv, solid);
    }
    for (int y = by0; y < by1; y++) {
        float py = y + 0.5f;
        uint64_t row = (uint64_t)y * d->sf.pitch;
        int sx0 = bx0, sx1 = bx1;

        for (int i = 0; i < 3; i++) {
            w.r[i] = dx[i] * (py - ay[i]);
            edge_span(&w.er[i], w.r[i], &sx0, &sx1);
        }
        if (d->kern == K_AFFINE) {
            for (int x = sx0; x < sx1; x++) {
                float px = x + 0.5f;
                float w0 = (w.r[0] - w.er[0].dy * (px - w.er[0].ax)) / area;
                float w1 = (w.r[1] - w.er[1].dy * (px - w.er[1].ax)) / area;
                float w2 = (w.r[2] - w.er[2].dy * (px - w.er[2].ax)) / area;
                float rw = w0 + w1 + w2;

                for (unsigned i = 0; i < na; i++) {
                    unsigned a = attrs[i];
                    bool flat = d->flat && (a == A_COL0 || a == A_COL1);

                    for (int k = 0; k < 4; k++) {
                        f.a[a][k] = flat ? pv->a[a][k] :
                                    (w0 * v0->a[a][k] + w1 * v1->a[a][k] +
                                     w2 * v2->a[a][k]) / rw;
                    }
                }
                shade(d, &f, x, y);
            }
            continue;
        }
        if (y < 0 || row >= d->sf.len || sx0 >= sx1) {
            continue;
        }
        sx1 = MIN((uint64_t)sx1, (d->sf.len - row) / bpp);
        if (sx0 >= sx1) {
            continue;
        }
        gr_px(&d->sf, sx0, y, true);
        gr_px(&d->sf, sx1 - 1, y, true);
        if (d->kern == K_SOLID) {
            uint8_t *p = d->sf.base + row + (uint64_t)sx0 * bpp;
            uint32_t px = pack_argb(solid);

            for (int x = sx0; x < sx1; x++, p += bpp) {
                if (plain) {
                    store_px(d->pf, p, px);
                } else {
                    float col[4] = { solid[0], solid[1], solid[2], solid[3] };

                    put_col(d, p, col, x, y);
                }
            }
        }
        if (plain && d->rec) {
            memset(d->rec + (size_t)(y - d->ry0) * d->rw + sx0 - d->rx0, 1,
                   sx1 - sx0);
        }
        if (d->kern == K_SOLID) {
            continue;
        }
        for (int x = sx0; x < sx1; x += CHUNK) {
            unsigned n = MIN(CHUNK, sx1 - x);
            uint8_t *p = d->sf.base + row + (uint64_t)x * bpp;
            float u[2][CHUNK], tv[2][CHUNK];
            uint32_t t0[CHUNK], t1[CHUNK];

            for (unsigned i = 0; i < ntex; i++) {
                tex_coords(&w, &d->tex[i], A_TEX0 + i, v, x, n, u[i], tv[i]);
            }
            if (raw || lc || over || tint) {
                near_row(&d->tex[0], u[0], tv[0], n, t0);
            }
            if (tint) {
                tint_row(d, p, t0, n, pv->a[A_COL0]);
                continue;
            }
            if (over) {
                near_row(&d->tex[1], u[1], tv[1], n, t1);
            }
            for (unsigned i = 0; i < n; i++, p += bpp) {
                float tc[2][2] = { { u[0][i], tv[0][i] } }, col[4];

                if (raw || lc || over) {
                    uint32_t tx = t0[i];

                    if (over && !tx) {
                        tx = t1[i];
                    } else if (over && tx >> 24 != 0xff) {
                        tx = over_px(tx, t1[i]);
                    } else if (lc) {
                        tx = luma_px(tx);
                    }
                    store_px(d->pf, p, tx);
                    continue;
                }
                if (ntex == 2) {
                    tc[1][0] = u[1][i];
                    tc[1][1] = tv[1][i];
                }
                kern_col(d, tc, col);
                if (plain) {
                    store_px(d->pf, p, pack_argb(col));
                } else {
                    put_col(d, p, col, x + i, y);
                }
            }
        }
    }
}

static void draw_tri_any(DrawState *d, const Vtx *v0, const Vtx *v1,
                         const Vtx *v2, const Vtx *pv)
{
    if (d->kern == K_PERSP) {
        draw_tri(d, v0, v1, v2, pv);
    } else {
        draw_tri_affine(d, v0, v1, v2, pv);
    }
}

static unsigned pick_kernel(NV18Celsius *s, DrawState *d)
{
    static const struct {
        unsigned kern, stages;
        uint32_t r[10];
    } tab[] = {
        { K_TEX0, 1, { 0x18200000, 0, 0x08200000, 0, 0x80, 0, 0x80, 0,
                       0x08, 0x1800 } },
        { K_YUV, 1, { 0, 0, 0x01080209, 0, 0, 0, 0xc00, 0, 0x0c, 0x2000 } },
        { K_LUMA, 1, { 0, 0, 0x01080000, 0, 0, 0, 0x20c0, 0, 0x0c, 0 } },
        { K_CHROMA, 1, { 0, 0, 0x01080208, 0, 0, 0, 0x30cd, 0, 0x010d0c00,
                         0 } },
        { K_OVER, 2, { 0x20201811, 0x181c193d, 0x20201811, 0x080c092d, 0xcd,
                       0xc00, 0xcd, 0x20000c00, 0x0c, 0x1c00 } },
        { K_GLYPH, 1, { 0x14181010, 0, 0x04140118, 0, 0xc0, 0, 0xcd, 0,
                        0x0f, 0x0c0d1c80 } },
        { K_IMAGE, 1, { 0x14181010, 0, 0x04140818, 0, 0xc0, 0, 0xcd, 0,
                        0x0f, 0x0c0d1c80 } },
    };
    static const uint16_t regs[10] = {
        0x260, 0x264, 0x268, 0x26c, 0x278, 0x27c, 0x280, 0x284, 0x288, 0x28c,
    };
    bool persp = false, proj = false, tint;

    tint = tint_blend(d) && d->flat && d->tex[0].on && !d->tex[0].linear;
    for (unsigned i = 0; i < s->nv; i++) {
        const Vtx *v = &s->v[i];

        if (v->rw != 1 || !(fabsf(v->x) < 1e15f) || !(fabsf(v->y) < 1e15f)) {
            persp = true;
        }
        for (int t = 0; t < 2; t++) {
            proj |= d->tex[t].on && v->a[A_TEX0 + t][3] != 1;
        }
        for (int k = 0; k < 4; k++) {
            tint &= v->a[A_COL0][k] >= 0 && v->a[A_COL0][k] <= 1;
        }
    }
    if (persp) {
        return K_PERSP;
    }
    if (!d->tex[0].on && !d->tex[1].on && d->flat) {
        return K_SOLID;
    }
    if (proj) {
        return K_AFFINE;
    }
    for (unsigned i = 0; i < ARRAY_SIZE(tab); i++) {
        bool match = tab[i].stages == d->stages;

        for (unsigned r = 0; r < 10 && match; r++) {
            match = (d->stages == 2 || !(r & 1)) ? M(regs[r]) == tab[i].r[r]
                                                 : true;
        }
        if (match && (tint || (tab[i].kern != K_GLYPH &&
                               tab[i].kern != K_IMAGE))) {
            return tab[i].kern;
        }
    }
    return K_AFFINE;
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
    unpack_argb(M(0x270), d->cst[0]);
    unpack_argb(M(0x274), d->cst[1]);
    unpack_abgr(M(0x2a8), d->cst[2]);
    d->cst[2][3] = 1;
    d->stages = (M(0x284) & 0x20000000) ? 2 : 1;
    for (unsigned st = 0; st < d->stages; st++) {
        rc_setup(s, &d->st[st], st);
    }
    for (int i = 0; i < 4; i++) {
        d->fin[i] = rc_decode(M(0x288) >> (24 - 8 * i), 1);
    }
    for (int i = 0; i < 3; i++) {
        d->fin[4 + i] = rc_decode(M(0x28c) >> (24 - 8 * i), 1);
    }
    d->alpha_test = M(0x300) & 1;
    d->alpha_func = M(0x33c);
    d->alpha_ref = M(0x340) & 0xff;
    d->blend = M(0x304) & 1;
    d->bf_src = M(0x344);
    d->bf_dst = M(0x348);
    d->beq = M(0x350);
    unpack_argb(M(0x34c), d->bcol);
    for (int i = 0; i < 4; i++) {
        if (!(M(0x358) & (1u << (i * 8)))) {
            d->keep |= 0xffu << (i * 8);
        }
    }
    d->load_old = d->blend || d->keep;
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

static void draw_prims(GrCtx *c, NV18Celsius *s, DrawState *d)
{
    Vtx *v = s->v;
    unsigned n = s->nv;

    switch (s->prim) {
    case PRIM_TRIANGLES:
        for (unsigned i = 0; i + 3 <= n; i += 3) {
            draw_tri_any(d, &v[i], &v[i + 1], &v[i + 2], &v[i + 2]);
        }
        break;
    case PRIM_TRIANGLE_STRIP:
        for (unsigned i = 0; i + 3 <= n; i++) {
            if (i & 1) {
                draw_tri_any(d, &v[i + 1], &v[i], &v[i + 2], &v[i + 2]);
            } else {
                draw_tri_any(d, &v[i], &v[i + 1], &v[i + 2], &v[i + 2]);
            }
        }
        break;
    case PRIM_TRIANGLE_FAN:
    case PRIM_POLYGON:
        for (unsigned i = 1; i + 2 <= n; i++) {
            draw_tri_any(d, &v[0], &v[i], &v[i + 1],
                     s->prim == PRIM_POLYGON ? &v[0] : &v[i + 1]);
        }
        break;
    case PRIM_QUADS:
        for (unsigned i = 0; i + 4 <= n; i += 4) {
            draw_tri_any(d, &v[i], &v[i + 1], &v[i + 2], &v[i + 3]);
            draw_tri_any(d, &v[i], &v[i + 2], &v[i + 3], &v[i + 3]);
        }
        break;
    case PRIM_QUAD_STRIP:
        for (unsigned i = 0; i + 4 <= n; i += 2) {
            draw_tri_any(d, &v[i], &v[i + 1], &v[i + 3], &v[i + 3]);
            draw_tri_any(d, &v[i], &v[i + 3], &v[i + 2], &v[i + 3]);
        }
        break;
    default:
        if (gr_warn_once(c, WARN_PRIM)) {
            qemu_log_mask(LOG_UNIMP, "nv18: celsius primitive %u not "
                          "drawn\n", s->prim);
        }
        break;
    }
}

static bool span_rect(Span *sp, Surface *sf, int x0, int y0, int x1, int y1)
{
    uint8_t *a = gr_px(sf, x0, y0, false), *b = gr_px(sf, x1 - 1, y1 - 1, false);

    if (!a || !b || sf->swizzled) {
        return false;
    }
    sp->p = a;
    sp->len = (x1 - x0) * sf->bpp;
    sp->step = sf->pitch;
    sp->rows = y1 - y0;
    return true;
}

static bool span_tex(Span *sp, TexUnit *t)
{
    if (!t->on) {
        memset(sp, 0, sizeof(*sp));
        return true;
    }
    if (t->sf.swizzled) {
        sp->p = t->sf.base;
        sp->len = (size_t)t->w * t->h * t->sf.bpp;
        sp->step = sp->len;
        sp->rows = 1;
        return sp->len <= t->sf.len;
    }
    return span_rect(sp, &t->sf, 0, 0, t->w, t->h);
}

static bool span_equal(const Span *sp, const uint8_t *data)
{
    for (size_t r = 0; r < sp->rows; r++) {
        if (memcmp(sp->p + r * sp->step, data + r * sp->len, sp->len)) {
            return false;
        }
    }
    return true;
}

static bool draw_spans(NV18Celsius *s, DrawState *d, Span *sp, int *box)
{
    float x0 = INFINITY, y0 = INFINITY, x1 = -INFINITY, y1 = -INFINITY;
    int bx0, by0, bx1, by1;

    for (unsigned i = 0; i < s->nv; i++) {
        x0 = MIN(x0, s->v[i].x);
        y0 = MIN(y0, s->v[i].y);
        x1 = MAX(x1, s->v[i].x);
        y1 = MAX(y1, s->v[i].y);
    }
    if (!isfinite(x0) || !isfinite(y0) || !isfinite(x1) || !isfinite(y1)) {
        return false;
    }
    bx0 = MAX(d->x0, (int)floorf(x0));
    by0 = MAX(d->y0, (int)floorf(y0));
    bx1 = MIN(d->x1, (int)ceilf(x1));
    by1 = MIN(d->y1, (int)ceilf(y1));
    box[0] = bx0;
    box[1] = by0;
    box[2] = bx1;
    box[3] = by1;
    return bx0 < bx1 && by0 < by1 && span_rect(&sp[0], &d->sf, bx0, by0, bx1, by1) &&
           span_tex(&sp[1], &d->tex[0]) && span_tex(&sp[2], &d->tex[1]);
}

static Memo *memo_find(NV18Celsius *s, DrawState *d, Span *sp)
{
    for (int i = 0; i < NR_MEMO; i++) {
        Memo *m = &s->memo[i];

        if (m->used && m->prim == s->prim && m->nv == s->nv &&
            !memcmp(&m->d, d, sizeof(*d)) &&
            !memcmp(m->span, sp, sizeof(m->span)) &&
            !memcmp(m->v, s->v, s->nv * sizeof(Vtx)) &&
            span_equal(&sp[1], m->data[1]) && span_equal(&sp[2], m->data[2])) {
            return m;
        }
    }
    return NULL;
}

static void memo_replay(Memo *m, DrawState *d, const int *box)
{
    const Span *sp = &m->span[0];
    unsigned bpp = d->sf.bpp;
    size_t w = box[2] - box[0];

    for (size_t r = 0; r < sp->rows; r++) {
        uint8_t *dst = (uint8_t *)sp->p + r * sp->step;
        const uint8_t *src = m->data[0] + r * sp->len;
        const uint8_t *mk = m->mask + r * w;

        if (m->full) {
            memcpy(dst, src, sp->len);
            continue;
        }
        for (size_t x = 0; x < w; x++) {
            if (mk[x]) {
                memcpy(dst + x * bpp, src + x * bpp, bpp);
            }
        }
    }
    gr_px(&d->sf, box[0], box[1], true);
    gr_px(&d->sf, box[2] - 1, box[3] - 1, true);
}

static void memo_store(NV18Celsius *s, DrawState *d, Span *sp, uint8_t *mask,
                       size_t mask_len)
{
    Memo *m = &s->memo[0];

    for (int i = 0; i < NR_MEMO; i++) {
        if (s->memo[i].used < m->used) {
            m = &s->memo[i];
        }
    }
    memcpy(&m->d, d, sizeof(*d));
    m->prim = s->prim;
    m->nv = s->nv;
    m->v = g_renew(Vtx, m->v, s->nv);
    memcpy(m->v, s->v, s->nv * sizeof(Vtx));
    memcpy(m->span, sp, sizeof(m->span));
    for (int i = 0; i < 3; i++) {
        m->data[i] = g_realloc(m->data[i], sp[i].len * sp[i].rows);
        for (size_t r = 0; r < sp[i].rows; r++) {
            memcpy(m->data[i] + r * sp[i].len, sp[i].p + r * sp[i].step,
                   sp[i].len);
        }
    }
    g_free(m->mask);
    m->mask = mask;
    m->full = !memchr(mask, 0, mask_len);
    m->used = ++s->draws;
}

static void draw_batch(NV18Gr *g, GrCtx *c, NV18Celsius *s)
{
    DrawState d, key;
    Span sp[3];
    int box[4];
    size_t n = 0;
    Memo *m;
    bool memo;

    if (!s->nv || !draw_setup(g, c, s, &d)) {
        return;
    }
    d.kern = pick_kernel(s, &d);
    memo = !d.blend && !d.keep && draw_spans(s, &d, sp, box);
    if (memo) {
        m = memo_find(s, &d, sp);
        if (m) {
            memo_replay(m, &d, box);
            gr_flush(g, &d.sf);
            m->used = ++s->draws;
            return;
        }
        memcpy(&key, &d, sizeof(d));
        d.rx0 = box[0];
        d.ry0 = box[1];
        d.rw = box[2] - box[0];
        n = (size_t)d.rw * (box[3] - box[1]);
        d.rec = g_malloc0(n);
    }
    draw_prims(c, s, &d);
    gr_flush(g, &d.sf);
    if (memo) {
        memo_store(s, &key, sp, d.rec, n);
    }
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

    unorm8_exact = true;
    for (int i = 0; i < 256; i++) {
        unorm8[i] = i / 255.0f;
        unorm8_exact &= unorm_round(unorm8[i]) == i;
    }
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
