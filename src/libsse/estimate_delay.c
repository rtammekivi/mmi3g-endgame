#include "sse.h"

typedef struct {
    int *f0;
    float *f4;
    int f8, f12, f16, f20, f24, f28, f32, f36;
    char f40;
} Search;

typedef struct {
    Complex *ref;
    void *plan;
    Complex *work;
} Transform;

typedef struct {
    int f0, f4, f8, f12, f16, f20, f24, f28, f32, f36, f40, f44;
    short *f48, *f52, *f56;
    float *f60;
    Transform fft;
    Search search;
} Bufs;

extern void fill_one(float *p, float v, int n);
extern void window_apply(const short *x, float *out, int n);
extern void transform_copy(void *t, int n, float *in, Complex *out);
extern void transform_load(void *t, int n, Complex *in, float *out);
extern float level_log(float x);
extern void clear_flags(Bufs *o);

static inline void mul_conj(Complex *const r, const Complex a, const Complex b)
{
    const float re = a.re * b.re + a.im * b.im;
    const float im = a.re * b.im - a.im * b.re;

    r->re = re;
    r->im = im;
}

static inline void correlate(const int n, void *const t, const short *const x, const Complex *const ref, float *const out,
    Transform *const fft, const int size)
{
    int i, j;
    const int half = n >> 1, bins = half + 1;
    int pos = 0;
    Complex *const work = fft->work;
    float *const tmp = (float *)(work + bins);

    fill_one(out, 0.0f, size);
    for (i = 7; i != 0; i--) {
        window_apply(x + pos, tmp, n);
        transform_copy(t, n, tmp, work);
        for (j = 0; j < bins; j++)
            mul_conj(&work[j], ref[j], work[j]);
        transform_load(t, n, work, tmp);
        for (j = 0; j < n; j++)
            out[pos + j] += tmp[j];
        pos += half;
    }
}

static inline void pick_delay(Search *s)
{
    int i, j, sum = 0;
    float level = 0.0f;

    for (i = 0; i < 8; i++) {
        int at = i, low = s->f0[i];
        float t;

        for (j = i + 1; j <= 8; j++)
            if (s->f0[j] < low) {
                low = s->f0[j];
                at = j;
            }
        {
            const int k = s->f0[i];

            s->f0[i] = s->f0[at];
            s->f0[at] = k;
        }
        t = s->f4[i];
        s->f4[i] = s->f4[at];
        s->f4[at] = t;
    }
    for (i = 2; i < 7; i++) {
        sum += s->f0[i];
        level += s->f4[i];
    }
    s->f28 = (sum + 2) / 5;
    level /= 5.0f;
    s->f36 = s->f0[6] - s->f0[2];
    s->f32 = ((int)(level + 0.5f) * 1000 - 7998293) / 3415;
}

static inline int estimate(const short *const x, Bufs *const o)
{
    int idle = 1;

    {
        Search *const s = &o->search;
        short *const out = o->f48;

        out[5] = 0;
        out[10] = 0;
        if (s->f12 > 0)
            s->f12--;
        else if (s->f20 <= 8) {
            if (s->f16 == 0) {
                out[5] = 32000;
                out[10] = -32000;
            }
            s->f16++;
            if (s->f16 > s->f8) {
                int count = o->f8;

                if (o->f40 - o->f44 < count)
                    count = o->f40 - o->f44;

                StarRec_PAL_memcpy(o->f56 + o->f44, x, count * 2);
                o->f44 += count;
                if (o->f44 >= o->f40) {
                    int i, at;
                    float level;

                    correlate(o->f16, o->fft.plan, o->f56, o->fft.ref, o->f60, &o->fft, o->f40);
                    level = 0.0f;
                    at = 0;
                    for (i = 0; i < o->f40; i++) {
                        float v = o->f60[i];

                        v = v > 0.0f ? v : -v;
                        if (v > level) {
                            level = v;
                            at = i;
                        }
                    }
                    s->f28 = s->f8 * o->f8 + at - (int)(o->f0 * 0.004f) - 5;
                    s->f0[s->f20] = s->f28;
                    s->f4[s->f20] = level_log(level);
                    s->f20++;
                    s->f16 = 0;
                    s->f12 = o->f0 * 900 / (o->f8 * 1000);
                    o->f44 = 0;
                }
            }
        } else {
            pick_delay(s);
            s->f40 = 1;
            idle = 0;
        }
    }
    return idle;
}

int estimate_delay(const short *const *in, int a, int b, Bufs *o)
{
    int idle = 0;

    if (o->f36 != 1)
        idle = 1;
    else
        idle = estimate(in[o->search.f24], o);
    if (!idle)
        clear_flags(o);
    return 0;
}
