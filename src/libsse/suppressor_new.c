#include "sse.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
typedef struct {
    float re, im;
} Bin;

typedef struct {
    int rate, speed, f8, size, channels, f20, f24, f28, f32, f36;
    float delay[4];
    const float *mix;
    int mixSize;
    float f64;
    int f68, f72;
    float f76, f80, f84;
    short h88;
    float f92, f96, f100;
    short h104;
    int f108, f112;
    float f116, f120;
    int f124;
    float f128, f132, f136, f140, f144;
    int f148;
} SuppressorConfig;

typedef struct {
    int low, size, channels;
    long mode;
    int bypass;
    Bin **weights;
    float *mix;
    void *f28, *f32;
    float f36;
    int f40;
    float f44, f48, f52;
    void *f56, *f60;
    int f64;
    void *f68;
    float f72, f76, f80;
    void *f84, *f88, *f92;
    int f96, f100, f104;
    short h108, h110;
    float f112;
    short h116;
    float f120, f124, f128;
    short h132, h134;
    int f136;
    unsigned short edges[6];
    int f152, f156;
    float f160, f164;
    int f168;
    float f172, f176;
    void *f180, *f184, *f188, *f192, *f196, *f200;
    int pad204[6];
    void *f228;
    float f232, f236, f240;
    int f244, f248;
    void *f252;
    int f256;
} Suppressor;

typedef struct {
    int channels;
    void *rows, *sum;
    float mean, active, upper, lower;
    void *flags;
} Frame;

extern double _Sin(double x, int n);
extern int reset_levels(Suppressor *);
static inline int max_int(int a, int b)
{
    return a < b ? b : a;
}

static inline int min_int(int a, int b)
{
    return a < b ? a : b;
}

static inline int clamp_int(int x, const int lo, const int hi)
{
    int r;

    if (x < lo)
        r = lo;
    else {
        r = x;
        if (r > hi)
            r = hi;
    }
    return r;
}

static inline void delay_weights(int channels, int speed, int rate, const float *delay, Bin **w, int n)
{
    int j, i;

    for (i = 0; i < channels; i++) {
        const float step = 6.2831855f / (float)rate * ((float)speed * delay[i] * 1.0e-6f);
        Bin *p = w[i];

        for (j = 0; j < n; j++) {
            p[j].re = (float)_Sin(j * step, 1);
            p[j].im = (float)_Sin(j * step, 0);
        }
    }
}

static inline void init_mix(float *dst, const float *src, int channels, int n)
{
    int i;

    if (src == 0) {
        const float v = 1.0f / (float)channels;

        for (i = 0; i < n; i++)
            dst[i] = v;
    } else
        StarRec_PAL_memcpy(dst, src, n * sizeof(float));
}

int suppressor_new(SseMem *const m, const SuppressorConfig *cfg, Suppressor **out, Frame **frame)
{
    Suppressor *o = 0;
    int n = 0;
    int mode = 2;
    int ret, i;

    if ((out == 0 | frame == 0) || cfg == 0)
        ret = 0x101;
    else if (*out != 0 && *frame != 0)
        ret = 0x104;
    else if ((*out != 0 && *frame == 0) || (*out == 0 && *frame != 0))
        ret = 0x101;
    else if (cfg->mix != 0 && cfg->mixSize < cfg->f8)
        ret = 0x115;
    else {
        Frame *s;

        *out = 0;
        *frame = 0;
        n = cfg->f8;
        if (cfg->f20 == 1 || cfg->f20 == 2 || cfg->f20 == 5) {
            if (cfg->f24 == 1)
                mode = 1;
            if (cfg->f24 == 2 && cfg->f28 != 1)
                mode = 1;
        }
        ret = mem_bytes(m, 32, (void **)frame);
        s = *frame;
        if (ret == 0) {
            s->mean = 1.0f;
            s->active = 1.0f;
            s->upper = 1.0f;
            s->lower = 0.0f;
            s->channels = cfg->channels;
            ret = mem_array(m, cfg->channels, cfg->size, 8, (void ***)&s->rows);
            if (ret == 0)
                ret = mem_alloc(m, cfg->size, 8, &s->sum);
            if (ret == 0 && mode != 1)
                ret = mem_alloc(m, n, 1, &s->flags);
            if (ret == 0) {
                ret = mem_bytes(m, 260, (void **)out);
                o = *out;
            }
        }
    }
    if (ret == 0) {
        const int last = n - 1;

        o->low = n;
        o->mode = mode;
        o->size = cfg->size;
        o->channels = cfg->channels;
        o->f36 = cfg->f64;
        o->f72 = cfg->f76;
        o->f76 = cfg->f80;
        o->f96 = MAX(cfg->f68, 2);
        o->f100 = MIN(cfg->f72, o->size - 3);
        o->f100 = MIN(o->f100, last);
        o->f104 = o->f100 - o->f96 + 1;
        o->f112 = cfg->f84;
        o->h116 = cfg->h88;
        o->f120 = cfg->f92;
        o->f124 = cfg->f96;
        o->f128 = cfg->f100;
        o->h132 = cfg->h104;
        if (cfg->f36 != 1 && cfg->f32 != 1) {
            o->f152 = clamp_int(cfg->f108, 1, 4);
            o->f156 = min_int(cfg->f112, last);
            o->f160 = cfg->f116;
            o->f164 = cfg->f120;
            o->f168 = cfg->f124;
            o->f172 = cfg->f128;
            o->f176 = cfg->f132;
            o->f232 = cfg->f136;
            o->f236 = cfg->f140;
            o->f240 = cfg->f144;
            o->f244 = cfg->f148;
            ret = mem_alloc(m, o->channels, 4, &o->f180);
            if (ret == 0)
                ret = mem_alloc(m, o->channels, 4, &o->f184);
            if (ret == 0)
                ret = mem_alloc(m, o->channels, 4, &o->f188);
            if (ret == 0)
                ret = mem_alloc(m, o->channels, 4, &o->f192);
            if (ret == 0)
                ret = mem_alloc(m, o->channels, 4, &o->f196);
            if (ret == 0)
                ret = mem_alloc(m, o->channels, 4, &o->f200);
            if (ret == 0)
                ret = mem_alloc(m, n, 4, &o->f228);
            if (ret == 0)
                ret = mem_scratch(m, MAX(o->channels, 3) * n, 4, &o->f252);
        }
        if (ret == 0) {
            const unsigned short edges[6] = {0, 11, 22, 35, 54, 129};

            for (i = 0; i < 6; i++)
                o->edges[i] = MIN(edges[i], n);
            if (cfg->f20 == 5 || cfg->f20 == 6)
                o->bypass = 1;
            else
                o->bypass = 0;
        }
        if (ret == 0 && o->bypass == 0) {
            ret = mem_array(m, o->channels, n, 8, (void ***)&o->weights);
            if (ret == 0)
                ret = mem_alloc(m, n, 4, (void **)&o->mix);
            if (ret == 0) {
                delay_weights(o->channels, cfg->speed, cfg->rate, cfg->delay, o->weights, n);
                init_mix(o->mix, cfg->mix, o->channels, n);
            }
            if (ret == 0 && o->f252 == 0)
                ret = mem_scratch(m, o->size, 4, &o->f252);
            if (ret == 0 && o->mode != 1) {
                ret = mem_alloc(m, n, 4, &o->f28);
                if (ret == 0)
                    ret = mem_alloc(m, n, 4, &o->f32);
                if (ret == 0)
                    ret = mem_array(m, o->channels, 5, 4, (void ***)&o->f56);
                if (ret == 0)
                    ret = mem_array(m, o->channels, 5, 4, (void ***)&o->f60);
                if (ret == 0)
                    ret = mem_array(m, o->channels, o->size, 8, (void ***)&o->f68);
                if (ret == 0)
                    ret = mem_alloc(m, o->f104, 4, &o->f84);
                if (ret == 0)
                    ret = mem_alloc(m, o->f104, 4, &o->f88);
                if (ret == 0)
                    ret = mem_alloc(m, o->f104, 4, &o->f92);
            }
        }
        if (ret == 0)
            ret = reset_levels(o);
    }
    return ret;
}
