#include "sse.h"
typedef struct {
    float f0, f4, f8, f12, f16, f20, f24, f28, f32, f36;
    float f40, f44;
    int f48, f52, f56;
    float f60;
} Band;

typedef struct {
    int n;
    Band *rows;
} Bands;

typedef struct {
    float f0, base, f8, depth, curve, scale;
} Rolloff;

typedef struct {
    int (*f0)(int id, int a, int b, int type, void *data, void *arg);
    void *f4;
    unsigned short h8;
} Tap;

typedef struct {
    Tap *f0, *f4, *f8;
} Taps;

typedef struct {
    float *f0, *f4, *f8, *f12, *f16;
    Bands f20;
    int f28, f32;
    int f36;
    unsigned f40;
    int f44;
    float f48;
    float f52;
    float f56, f60, f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104;
    Rolloff f108, f132;
    Taps *f156;
} Obj;

typedef struct {
    int f0, f4, f8, f12;
    float *f16, *f20;
} In;

typedef struct {
    float *f0, *f4, *f8;
} Out;

extern void smooth_bins(const Obj *const o, float *const a);
extern void FUN_0002829c(const Obj *const o, const Bands *const b, const unsigned n, const float *const level, const float *p, const float *floor, const float *acc);
extern void blend_ramp(const int start, const int end, const float *const a, const float *const b, float *const dst, const int whole, const float gain0, const float gain1, const float lo, const float hi, const float pull, const float step);
extern void vec_exp(const float *const src, float *const dst, const int n);
static float rolloff_gain(float freq, const Rolloff *r)
{
    float ratio = freq * r->scale;
    float curve = r->curve;

    return r->base + r->depth / (1.0f + ratio * ratio * curve);
}

static __inline__ void warm_up(Obj *const o, Bands *const b, const unsigned n, const float *const level, const float *const p, float *const floor, float *const acc)
{
    int i, j;
    float k;

    if (n <= 1) {
        k = 1.0f;
        for (j = 0; j < b->n; j++) {
            b->rows[j].f36 = 0.0f;
            b->rows[j].f20 = 0.0f;
            b->rows[j].f4 = 0.0f;
        }
        StarRec_PAL_memcpy(acc, p, o->f28 * 4);
    } else
        k = o->f64;
    for (i = 0; i < o->f28; i++)
        floor[i] += (level[i] - floor[i]) * k;
    smooth_bins(o, floor);
    smooth_bins(o, floor);
    FUN_0002829c(o, b, n, level, p, floor, acc);
}

static __inline__ float quad(const float x, const float a, const float b)
{
    return b + x * a * (x * a);
}

static __inline__ void band_gains(const Obj *const o, const Bands *const b)
{
    int i;
    Band *const rows = b->rows;

    for (i = 0; i < b->n; i++) {
        Band *const r = &rows[i];
        const float k = o->f56;

        r->f24 = k;
        if (r->f12 < o->f72) {
            r->f24 = -(o->f76 * r->f12) * k;
            if (r->f24 > -r->f12)
                r->f24 = -r->f12;
        } else {
            float g, h;

            g = rolloff_gain(r->f16, &o->f108);
            h = rolloff_gain(r->f36, &o->f132);
            r->f24 = g * h * quad(r->f20, o->f92, o->f88) * k;
            r->f24 = o->f60 > r->f24 ? r->f24 : o->f60;
        }
    }
}

static __inline__ float vote(const float *const level, const float *const floor, const int lo, const int hi, const float g)
{
    int j;
    float s = 0.0f;

    for (j = lo; j < hi; j++) {
        if (level[j] > floor[j])
            s += g;
        else
            s -= g;
    }
    return s;
}

static __inline__ void band_votes(Obj *const o, const Bands *const b, const float *const level, const float *const floor)
{
    int i, n;
    int count = 0;
    float sum = 0.0f;
    Band *const rows = b->rows;
    float s, r;

    o->f52 = -3000.0f;
    for (i = 0; i < b->n; i++) {
        rows[i].f28 = 0.0f;
        rows[i].f32 = 1.0f;
        if (rows[i].f12 < o->f96 && rows[i].f16 < o->f108.f8) {
            o->f52 = o->f52 > rows[i].f8 ? o->f52 : rows[i].f8;
            s = vote(level, floor, rows[i].f48, rows[i].f52, rows[i].f24);
            sum += s * rows[i].f60;
            count++;
        }
    }
    if (count > 0 && count < b->n) {
        r = (float)count / (float)(b->n - 1);
        sum /= (float)count;
        for (i = 0; i < b->n; i++) {
            if (rows[i].f12 > o->f96 && rows[i].f20 > o->f100) {
                rows[i].f32 = sum;
                rows[i].f28 = r;
            }
        }
    }
}

static __inline__ void band_blend(const Obj *const o, const Bands *const b, const float *const level, const float *const floor)
{
    int i;
    const int last = b->n - 1;
    const Band *const rows = b->rows;
    const float lim = o->f52 + o->f104;
    int lo, hi, mid, prev, next;

    for (i = 0; i <= last;) {
        lo = i == 0 ? 0 : rows[i].f48;
        hi = i == last ? o->f28 : rows[i].f52;
        mid = (lo + hi + 1) >> 1;
        prev = i - 1 >= 0 ? i - 1 : 0;
        blend_ramp(lo, mid, level, floor, o->f12, 1, rows[prev].f24, rows[i].f24, lim, rows[i].f32, rows[i].f28, rows[i].f60);
        next = i + 1 < last ? i + 1 : last;
        blend_ramp(mid, hi, level, floor, o->f12, 0, rows[i].f24, rows[next].f24, lim, rows[i].f32, rows[i].f28, rows[i].f60);
        i++;
    }
}

static __inline__ void spectrum(const Obj *const o, const float *const src, float *const mag, float *const pow)
{
    int i;

    vec_exp(src, mag, o->f28);
    for (i = 0; i < o->f28; i++)
        pow[i] = mag[i] * mag[i];
}

static __inline__ void accumulate2(const Obj *const o, float *const a)
{
    int i;

    for (i = 0; i < o->f28; i++)
        a[i] += o->f12[i];
}

static __inline__ void floor_at(float *const a, const int n, const float m)
{
    int i;

    for (i = 0; i < n; i++)
        if (m > a[i])
            a[i] = m;
}

static __inline__ void report(const Obj *const o, const Out *const out)
{
    if (o->f156 != 0 && o->f156->f0 != 0)
        o->f156->f0->f0(o->f156->f0->h8, 0, o->f28, 6, out->f8, o->f156->f0->f4);
    if (o->f156 != 0 && o->f156->f4 != 0)
        o->f156->f4->f0(o->f156->f4->h8, 0, o->f28, 6, out->f4, o->f156->f4->f4);
    if (o->f156 != 0 && o->f156->f8 != 0)
        o->f156->f8->f0(o->f156->f8->h8, 0, o->f28, 6, out->f0, o->f156->f8->f4);
}

int suppress_run(unsigned n, In *in, Obj *o, Out *out)
{
    int j;
    int ret = 0;

    if (n <= o->f40)
        warm_up(o, &o->f20, n, in->f20, in->f16, o->f0, o->f8);
    else {
        FUN_0002829c(o, &o->f20, n, in->f20, in->f16, o->f0, o->f8);
        band_gains(o, &o->f20);
        band_votes(o, &o->f20, in->f20, o->f0);
        band_blend(o, &o->f20, in->f20, o->f0);
        accumulate2(o, o->f0);
    }
    floor_at(o->f0, o->f28, 0.0f);
    StarRec_PAL_memcpy(out->f0, o->f0, o->f28 * 4);
    for (j = 0; j < o->f28; j++)
        out->f0[j] += 175.0f;
    spectrum(o, out->f0, o->f4, o->f8);
    StarRec_PAL_memcpy(o->f16, in->f20, o->f28 * 4);
    report(o, out);
    return ret;
}
