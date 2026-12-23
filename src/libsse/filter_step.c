#include "sse.h"
typedef struct {
    float *f0;
    void *f4;
    int f8, f12, f16;
    float f20, f24, f28, f32, f36;
    unsigned f40, f44, f48, f52;
    float f56, f60, f64;
    char p68[8];
    float *f76;
    char p80[12];
    int f92;
    char p96[8];
    unsigned f104;
    short f108;
} Limiter;

typedef struct {
    int f0;
    float f4, f8, f12;
    float *f16;
    void *f20;
    float *f24;
    Limiter *f28;
    void *f32;
    char p36[4];
    short f40, f42;
} Filter;

typedef struct {
    short *f0;
} Out;

extern short frame_rms(const short *samples, int n);
extern void loudness_run(float *x, void *o);
extern void biquad(void *s, const float *coef, float *x, int n);
extern void periodogram_step(Limiter *an, const float *const *frames);
extern int limit_ring(float *p, int n, int c, int count, float g, float *out, void *s);
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLIP(x, m) ((x) < -(m) ? (short)-(m) : (x) > (m) ? (short)(m) : (short)(x))
static inline void limit(Limiter *const s, const float *const x, short *const out, float top)
{
    int i, j, pos, end;
    int size = s->f12;

    pos = s->f16 + s->f8 - 1;
    if (pos >= size)
        pos -= size;
    end = pos + s->f92;
    if (end >= size) {
        int rest;

        end -= size;
        rest = size - pos;
        StarRec_PAL_memcpy(s->f0 + pos, x, rest * 4);
        StarRec_PAL_memcpy(s->f0, x + rest, end * 4);
    } else {
        end -= pos;
        StarRec_PAL_memcpy(s->f0 + pos, x, end * 4);
    }
    if (s->f108 == 1) {
        s->f20 = *s->f76 * 0.4f + s->f20 * 0.6f;
        top = 32767.0f;
        if (s->f20 > 0.0f)
            top = s->f28 / s->f20;
        top = top > 32767.0f ? 32767.0f : top;
    }
    limit_ring(s->f0, s->f12, s->f16, s->f92, top, &s->f24, s->f4);
    i = 0;
    end = s->f16 + s->f92;
    if (end >= s->f12) {
        end -= s->f12;
        for (j = s->f16; j < s->f12; j++)
            out[i++] = CLIP(s->f0[j], top);
        for (j = 0; j < end; j++)
            out[i++] = CLIP(s->f0[j], top);
    } else for (j = s->f16; j < end; j++)
            out[i++] = CLIP(s->f0[j], top);
    s->f16 = end;
}

int filter_step(const short *in, int unused, const float *const *frames, int limiting, int filtering, int other, int loudness, Filter *o, Out *out)
{
    float *x;
    float gain;
    int i;

    o->f40 = frame_rms(in, o->f0);
    if ((other | filtering | limiting | loudness) == 0 && o->f4 == 1.0f)
        StarRec_PAL_memcpy(out->f0, in, o->f0 * 2);
    else {
        gain = o->f4;
        x = o->f24;
        for (i = 0; i < o->f0; i++)
            x[i] = in[i];
        if (loudness != 0)
            loudness_run(x, o->f32);
        if (limiting != 0)
            gain *= o->f28->f60;
        for (i = 0; i < o->f0; i++)
            x[i] *= gain;
        if (filtering != 0)
            biquad(o->f20, o->f16, x, o->f0);
        if (limiting != 0) {
            Limiter *s;

            periodogram_step(o->f28, frames);
            if (o->f28->f108 == 0)
                *o->f28->f76 = 1.0f;
            limit(o->f28, x, out->f0, o->f12);
            s = o->f28;
            if (s->f24 < s->f36) {
                s->f40 += s->f104;
                s->f44 = 0;
            } else {
                if (s->f40 != 0)
                    s->f40 -= (unsigned)s->f64;
                s->f44 += s->f104;
            }
            if (s->f40 > s->f48) {
                s->f60 /= s->f56;
                s->f60 = MAX(s->f60, s->f36);
                s->f40 = 0;
                s->f44 = 0;
            }
            if (s->f44 > s->f52) {
                s->f60 *= s->f56;
                s->f60 = MIN(s->f60, 1.0f);
                s->f40 = 0;
                s->f44 = 0;
            }
        } else for (i = 0; i < o->f0; i++)
                out->f0[i] = CLIP(x[i], o->f12);
    }
    o->f42 = frame_rms(out->f0, o->f0);
    return 0;
}
