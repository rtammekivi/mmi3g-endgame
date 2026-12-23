#include "level_math.h"

typedef struct {
    int (*fn)(unsigned short id, int channel, int n, int size, const void *data, void *user);
    void *user;
    unsigned short id;
} Tap;

typedef struct {
    Tap *spectrum;
    Tap *output;
} Taps;

typedef struct {
    int f0;
    int frame;
    int fft;
    int bins;
    int blocks;
    int size;
    int pos;
    void *transform;
    void *overlap;
    float *window;
    void *adapt;
    float *ring;
    float *buf;
    int mode;
    int delay;
    void *limiter;
    float *weights;
    int weighted;
    void *tracker;
    float **level;
    float ref;
    float f84;
    float scale;
    float limit;
    short rms;
    Taps *taps;
} Synthesis;

extern void transform_load(void *o, int n, const float *in, float *out);
extern void ring_convolve(float *a, int len, int count, int size, int start, const float *b, float *dst);
extern void scale_ring(float *buf, int pos, int n1, int n, float scale, void *p, void *q);
extern void max_abs(const float *a, int n, float *out);
extern void track_gain(void *prev, void *tracker, float **level, float peak) __asm__("FUN_0002a8c0");
extern int limit_ring(float *ring, int size, int pos, int n, float limit, float *gain, void *limiter)
    __asm__("FUN_00026a4c");
extern void clip_shorts(float *a, int off, int n, int total, float limit, short *dst);
extern void fill_one(float *p, int n, float v);
extern short frame_rms(const short *samples, int n);

static __inline__ float ratio_exp(const float x)
{
    FloatBits u;
    short n;

    if (x == 0.0f)
        u.f = 1.0f;
    else {
        u.f = x * 0.1660964f;
        n = (short)u.f;
        if (u.f < 0.0f)
            n = n - 1;
        u.f -= n;
        u.f = (0.34270835f * u.f + 0.6520217f) * u.f + 1.0023915f;
        u.s.hi = (u.s.hi & 0x407f) | ((n + 127) << 7);
    }
    return u.f;
}

int synthesize(const float *spec, int adapt, int leveled, int active, void *prev, Synthesis *o, short **w)
{
    float peak;
    float wrapped_peak;
    float gain = 1.0f;
    float *buf = o->buf;
    float *in = (float *)spec;
    int pos, first, rest, i;
    float scale;

    if (o->weighted != 0) {
        const int bins = o->bins;

        in = buf;
        i = 0;
        if (i < bins) {
            const float *g = o->weights;

            for (; i < bins; i++) {
                const float v = *g;

                in[2 * i] = spec[2 * i] * v;
                in[2 * i + 1] = spec[2 * i + 1] * *g++;
            }
        }
    }
    transform_load(o->transform, o->fft, in, buf);
    ring_convolve(buf, o->fft, o->blocks, o->size, o->pos, o->window, o->ring);
    pos = o->pos;
    if (o->mode == 2) {
        pos = o->pos + o->delay - 1;
        if (pos >= o->size)
            pos -= o->size;
    }
    first = o->size - pos;
    if (first > o->frame)
        first = o->frame;
    scale = o->scale * o->ref;
    if (leveled) {
        const float x = **o->level;

        if (x != 0.0f)
            scale *= ratio_exp(x);
    }
    scale_ring(o->ring, pos, first, o->frame, scale, adapt ? o->adapt : 0, o->overlap);
    if (leveled) {
        rest = o->frame;
        peak = 0.0f;
        max_abs(o->ring + pos, first, &peak);
        rest -= first;
        if (rest > 0) {
            wrapped_peak = 0.0f;
            max_abs(o->ring, rest, &wrapped_peak);
            peak = peak > wrapped_peak ? peak : wrapped_peak;
        }
        {
            const float ratio = peak / o->ref;

            track_gain(prev, o->tracker, o->level, ratio);
        }
    }
    if (o->mode == 2)
        limit_ring(o->ring, o->size, o->pos, o->frame, o->limit, &gain, o->limiter);
    first = o->size - o->pos;
    if (first > o->frame)
        first = o->frame;
    if (active)
        clip_shorts(o->ring, o->pos, first, o->frame, o->limit, w[0]);
    else {
        rest = o->frame - first;
        if (first > 0)
            fill_one(o->ring + o->pos, first, 0.0f);
        if (rest > 0)
            fill_one(o->ring, rest, 0.0f);
    }
    o->rms = frame_rms(w[0], o->frame);
    o->pos += o->frame;
    if (o->pos >= o->size)
        o->pos -= o->size;
    if (o->taps != 0 && o->taps->spectrum != 0)
        o->taps->spectrum->fn(o->taps->spectrum->id, 0, o->bins, 9, spec, o->taps->spectrum->user);
    if (o->taps != 0 && o->taps->output != 0)
        o->taps->output->fn(o->taps->output->id, 0, o->frame, 2, w[0], o->taps->output->user);
    return 0;
}
