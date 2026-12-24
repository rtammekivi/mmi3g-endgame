#include "sse.h"

extern double sqrt(double x);
void *memcpy(void *dst, const void *src, unsigned int size);

typedef struct {
    float f0, f4, f8, f12, f16, f20;
    int f24, f28, f32;
    float f36;
    int f40[6];
} Band;

typedef struct {
    int n;
    Band *band;
} Bands;

typedef struct {
    float *row[6];
    void *f24;
    Bands *f28;
    float f32, f36, f40, f44, f48;
} Stage;

typedef struct {
    char p0[80];
    char f80, f81, f82, f83, f84, f85, f86, f87;
} Frame;

typedef struct {
    int (*fn)(int id, int a, int n, int type, const void *data, int arg);
    int arg;
    unsigned short id;
} Hook;

typedef struct {
    Hook *hook[12];
} Hooks;

typedef struct {
    int f0, f4, f8, f12;
    const int *f16;
    float f20, f24, f28;
    int f32;
    float f36, f40, f44, f48, f52, f56, f60, f64, f68, f72, f76, f80, f84, f88;
    int f92, f96, f100, f104, f108, f112;
    float f116, f120, f124, f128;
    Hooks *f132;
} Mixer;

typedef struct {
    int f0;
    Band *f4;
    Complex *f8;
    float *f12, *f16, *f20, *f24, *f28, *f32;
    float f36;
} Out;

void copy_complex(Complex *dst, const Complex *src, int n);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ABS(x) ((x) > 0.0f ? (x) : -(x))
#define NOTIFY(k, n, t, p) \
    if (o->f132 && o->f132->hook[k]) \
        o->f132->hook[k]->fn(o->f132->hook[k]->id, 0, n, t, p, o->f132->hook[k]->arg)

static __inline__ float excess(const float x, const float y)
{
    const float r = (x - y) / (y + 1.0e-6f);

    return MAX(r, 0.0f);
}

static __inline__ void mix_band(Band *const d, const Band *const a, const Band *const b, const float w,
    const float v)
{
    memcpy(d, a, sizeof(Band));
    d->f8 = w * a->f8 + v * b->f8;
    d->f0 = w * a->f0 + v * b->f0;
    d->f4 = w * a->f4 + v * b->f4;
    d->f12 = w * a->f12 + v * b->f12;
    d->f36 = w * a->f36 + v * b->f36;
    d->f20 = w * a->f20 + v * b->f20;
    d->f16 = w * a->f16 + v * b->f16;
}

static __inline__ void report(Mixer *o, Out *out)
{
    NOTIFY(9, o->f4, 6, out->f12);
    NOTIFY(10, o->f4, 6, out->f16);
    NOTIFY(11, o->f4, 6, out->f20);
    NOTIFY(6, o->f4, 6, out->f24);
    NOTIFY(7, o->f4, 6, out->f28);
    NOTIFY(8, o->f4, 6, out->f32);
    NOTIFY(4, 1, 4, &o->f96);
    NOTIFY(5, 1, 4, &o->f100);
    NOTIFY(2, 1, 6, &o->f124);
    NOTIFY(3, 1, 6, &o->f128);
}

int mixer_step(Complex **spec, Stage *s, Frame *f, Mixer *o, Out *out)
{
    float d0[20], d1[20];
    char on[20];
    float *p0[2], *p1[2], *p2[2], *p3[2], *p4[2], *p5[2];
    int count, start;
    int use = 1;
    int both;
    Band *const a = s[0].f28->band;
    Band *const b = s[1].f28->band;
    Band *const c = out->f4;
    float g0, g1, d, w0, w1, w, v;
    int k;

    for (k = 0; k < 2; k++) {
        p0[k] = s[k].row[0];
        p1[k] = s[k].row[1];
        p2[k] = s[k].row[2];
        p3[k] = s[k].row[3];
        p4[k] = s[k].row[4];
        p5[k] = s[k].row[5];
    }
    start = o->f0;
    count = o->f4 - start;
    NOTIFY(0, o->f4, 9, spec[0]);
    NOTIFY(1, o->f4, 9, spec[1]);
    if (f->f87 || !f->f81)
        use = 0;
    if (o->f12 == 1) {
        if (use) {
            const float x = s[0].f48;
            const float y = s[1].f48;
            float r;

            r = x / MAX(y, 1.0f);
            if (r > o->f80) {
                o->f96 += (unsigned short)(o->f88 * (r - o->f80));
                o->f96 = MIN(o->f96, o->f92);
            }
            r = y / MAX(x, 1.0f);
            if (r > o->f84) {
                o->f100 += (int)(o->f88 * (r - o->f84));
                o->f100 = MIN(o->f100, o->f92);
            }
        }
    } else if (o->f12 == 2) {
        float *const *const num = p4;
        float *const *const den = p1;
        const int *const edge = o->f16;
        float *const avg0 = &o->f20;
        float *const avg1 = &o->f24;
        const float limit = o->f28;
        const int least = o->f32;
        const float scale = o->f36;
        const float most = o->f40;
        const float rate = o->f44;
        int n = 0, n1 = 0, up = 0, down = 0;
        int i, j;

        for (i = 0; i < 20; i++) {
            float s0 = 0.0f, s1 = 0.0f, s2 = 0.0f, s3 = 0.0f;

            for (j = edge[i]; j < edge[i + 1]; j++) {
                s0 += num[0][j];
                s1 += den[0][j];
                s2 += num[1][j];
                s3 += den[1][j];
            }
            d0[i] = excess(s0, s1);
            d1[i] = excess(s2, s3);
            on[i] = d0[i] > limit || d1[i] > limit;
            if (on[i]) {
                n++;
                n1 += d0[i] > d1[i];
            }
        }
        if (n >= least) {
            const float part = (float)n1 / (float)n;

            for (i = 0; i < 20; i++) {
                if (on[i]) {
                    const float m = (d0[i] + d1[i]) * 0.5f * scale;

                    if (part > most && d0[i] > m)
                        up++;
                    else if (1.0f - part > most)
                        down += d1[i] > m;
                }
            }
        }
        *avg0 += ((float)up - *avg0) * rate;
        *avg1 += rate * ((float)down - *avg1);
        if (use) {
            if (o->f20 > o->f48)
                o->f96 = o->f92;
            if (o->f24 > o->f52)
                o->f100 = o->f92;
        }
    }
    if (use) {
        if (o->f96 > 0)
            o->f96--;
        if (o->f100 > 0)
            o->f100--;
    }
    if (o->f8 == 1) {
        if (o->f96 > 100 && o->f100 > 100) {
            o->f116 = o->f64;
            o->f120 = o->f76;
        } else if (o->f96 > 100) {
            o->f116 = o->f56;
            o->f120 = o->f72;
        } else if (o->f100 > 100) {
            o->f116 = o->f60;
            o->f120 = o->f68;
        }
    } else if (o->f8 == 2) {
        if (o->f104 == 0) {
            int hit = f->f83;

            if (!f->f80)
                hit = MAX(o->f96, o->f100) == o->f92;
            if (hit)
                o->f108++;
            else
                o->f108 = 0;
            if (o->f108 > o->f112) {
                if (o->f96 > 100 && o->f100 == 0) {
                    o->f116 = o->f56;
                    o->f120 = o->f72;
                    o->f104 = 1;
                } else if (o->f100 > 100 && o->f96 == 0) {
                    o->f120 = o->f68;
                    o->f116 = o->f60;
                    o->f104 = 1;
                }
            }
        }
    }
    o->f124 = o->f124 * 0.6f + o->f116 * 0.4f;
    o->f128 = o->f128 * 0.6f + o->f120 * 0.4f;
    g0 = o->f124;
    g1 = o->f128;
    d = g0 - g1;
    if (ABS(d) > 0.1f)
        out->f36 = MAX(s[0].f48, s[1].f48);
    else if (d > 0.0f)
        out->f36 = s[0].f48;
    else
        out->f36 = s[1].f48;
    {
        const Complex *const x = spec[0];
        const Complex *const y = spec[1];

        for (k = 0; k < start; k++) {
            out->f8[k].re = x[k].re * g0 + y[k].re * g1;
            out->f8[k].im = x[k].im * g0 + y[k].im * g1;
        }
    }
    if (count > 0)
        copy_complex(out->f8 + start, spec[0] + start, count);
    w0 = (float)sqrt(g0) * g0;
    w1 = (float)sqrt(g1) * g1;
    for (k = 0; k < start; k++) {
        out->f28[k] = p0[0][k] * w0 + p0[1][k] * w1;
        out->f24[k] = p1[0][k] * w0 + p1[1][k] * w1;
        out->f16[k] = p3[0][k] * w0 + p3[1][k] * w1;
        out->f12[k] = p4[0][k] * w0 + p4[1][k] * w1;
    }
    w = g0 * g0;
    w = MIN(w, 1.0f);
    v = 1.0f - w;
    both = 0;
    if (w > 0.1f && w < 0.9f)
        both = 1;
    for (k = 0; k < start; k++) {
        out->f20[k] = w * p5[0][k] + v * p5[1][k];
        out->f32[k] = w * p2[0][k] + v * p2[1][k];
    }
    if (both) {
        for (k = 0; k < start; k++) {
            out->f20[k] = (out->f20[k] + MAX(p5[0][k], p5[1][k])) * 0.5f;
            out->f32[k] = (out->f32[k] + MAX(p2[0][k], p2[1][k])) * 0.5f;
        }
    }
    for (k = 0; k < out->f0; k++)
        mix_band(&c[k], &a[k], &b[k], w, v);
    if (both) {
        for (k = 0; k < out->f0; k++) {
            c[k].f8 = (c[k].f8 + MAX(a[k].f8, b[k].f8)) * 0.5f;
            c[k].f0 = (c[k].f0 + MAX(a[k].f0, b[k].f0)) * 0.5f;
            c[k].f4 = (c[k].f4 + MAX(a[k].f4, b[k].f4)) * 0.5f;
            c[k].f12 = (c[k].f12 + MAX(a[k].f12, b[k].f12)) * 0.5f;
            c[k].f36 = (c[k].f36 + MAX(a[k].f36, b[k].f36)) * 0.5f;
            c[k].f20 = MAX(a[k].f20, b[k].f20);
            c[k].f16 = (c[k].f16 + MAX(a[k].f16, b[k].f16)) * 0.5f;
        }
    }
    report(o, out);
    return 0;
}
