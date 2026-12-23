#include "sse.h"

typedef struct {
    int (*fn)(int, int, int, int, void *, int);
    int f4;
    unsigned short id;
} Hook;

typedef struct {
    Hook *h[4];
} Hooks;

typedef struct {
    int f0, f4, f8, bins, size, pos;
    float *f24, *f28;
    void *f32, *f36, *f40;
    float *frame;
    float f48[3];
    int step;
    int f64;
    short h68, h70;
    float f72;
    char reset;
    Hooks *hooks;
} Framer;

typedef struct {
    float *spectrum;
    int active, percent, silent;
} Frame;

extern short frame_rms(const short *in, int n) __asm__("FUN_00025c24");
extern void range_stats(const short *, int, short, short *, float *);
extern void ring_load(const short *in, int pos, int n, int step, int size, int fill, void *coef, void *state,
    float *ring) __asm__("FUN_000131d0");
extern void overlap_mul(int pos, int len, int fill, int step, int size, float *window, float *ring, float *dst) __asm__(
    "FUN_0001338c");
extern void transform_copy(void *, int, float *, float *);

#define ABS(a) ((a) > 0.0f ? (a) : -(a))

int frame_step(const short *const h, void *const flag, Framer *s, Frame *t)
{
    float *const frame = s->frame;
    int i;
    short clipped;
    float x, limit, sum;

    s->h70 = frame_rms(h, s->f4);
    range_stats(h, s->f4, s->h68, &clipped, s->f48);
    t->percent = (clipped * 100 + (s->f4 >> 1)) / s->f4;
    if (clipped > 0)
        t->active = 4;
    else if (t->active > 0)
        t->active--;
    ring_load(h, s->pos, s->f4, s->step, s->size, s->reset, flag ? s->f32 : 0, s->f36, s->f24);
    overlap_mul(s->pos, s->f4, s->step, s->f8, s->size, s->f28, s->f24, frame);
    transform_copy(s->f40, s->f8, frame, t->spectrum);
    t->silent = 0;
    x = ABS(t->spectrum[0]) + ABS(t->spectrum[1]);
    limit = x > 0.0f ? s->f72 * x * 1.015625f : 0.0f;
    sum = 0.0f;
    for (i = 0; i < s->bins; i++)
        sum += ABS(t->spectrum[2 * i]) + ABS(t->spectrum[2 * i + 1]);
    if (!(sum > limit))
        t->silent = 1;
    t->spectrum[0] = 0.0f;
    t->spectrum[1] = 0.0f;
    s->pos += s->f4;
    if (s->pos >= s->size + s->step)
        s->pos -= s->size + s->step;
    s->reset = 0;
    if (s->hooks && s->hooks->h[0])
        s->hooks->h[0]->fn(s->hooks->h[0]->id, 0, 1, 4, &t->active, s->hooks->h[0]->f4);
    return 0;
}
