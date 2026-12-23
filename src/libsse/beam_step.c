#include "sse.h"

typedef struct {
    float *power;
    float *smooth;
    float level;
    float peaks[7];
    float floors[7];
    int hold;
} Channel;

typedef struct {
    int (*fn)(int id, int a, int b, int type, const void *data, int arg);
    int arg;
    unsigned short id;
} Hook;

typedef struct {
    Hook *hook[3];
} Hooks;

typedef struct {
    int f0, f4, f8, f12, f16, f20;
    float f24;
    int f28, f32, f36, f40, f44, f48, f52;
    Channel *f56;
    float **f60;
    float f64, f68;
    int f72;
    Complex **f76, *f80, **f84, **f88;
    float f92, f96;
    Complex **f100;
    int f104;
    void *f108, *f112;
    float f116, f120, f124;
    int f128;
    unsigned f132;
    Complex *f136;
    Hooks *f140;
} Beam;

typedef struct {
    Complex *f0;
} Out;

extern void echo_update(Complex *const *scratch, Complex *echo, Complex *const *diff, Complex *const *weights,
    Complex *const *inputs, float rate, float share, float floor, const unsigned char *flags, int count, int start,
    int len, int size, Complex *tmp);
extern void cross_update(Complex *const *scratch, Complex *const *diff, Complex *const *weights,
    Complex *const *inputs, float rate, float share, float floor, int ref, const unsigned char *flags, int count,
    int start, int len, int size, Complex *tmp);
extern void copy_complex(Complex *dst, const Complex *src, int n);
extern void band_level(unsigned frames, const float *x, float *power, float *smooth, float dt, float *out, int *cnt,
    float *lo, float *hi, int n);
extern void channel_weights(float speed, int channels, int n, const Channel *ch, float gain, float ratio,
    float *const *weights, int *count);
extern void weighted_sum(int rows, Complex *const *src, Complex *dst, float *const *weight, int n, int total);
extern void row_diff(Complex *const *dst, Complex *const *src, int n, int len);
extern void canceller_step(Complex *out, const Complex *in, Complex *const *rows, float a, float b, float c, float d,
    void *e, void *f, int n, int pos, int size, int len, Complex *tmp);

#define NOTIFY(k, t, p) \
    if (o->f140 && o->f140->hook[k]) \
        o->f140->hook[k]->fn(o->f140->hook[k]->id, 0, o->f4, t, p, o->f140->hook[k]->arg)

int beam_step(Complex **in, Complex *echo, const unsigned char *flags, Beam *o, float rate, float level,
    Out *p)
{
    const Complex *cur;
    Complex *const *rows;
    int i;

    if (o->f36 == 2 && o->f40 == 2) {
        echo_update(o->f76, o->f80, o->f84, o->f88, in, rate, o->f92, o->f96, flags, o->f28, o->f12, o->f20, o->f8, o->f136);
        in = o->f76;
    } else {
        if (o->f36 == 2 && o->f40 == 1) {
            int ref = 0;

            if (o->f44 != 0 && o->f0 == 1)
                ref = 1;
            cross_update(o->f76, o->f84, o->f88, in, rate, o->f92, o->f96, ref, flags, o->f28, o->f12, o->f20, o->f8, o->f136);
        }
        if (o->f48 == 0)
            copy_complex(o->f80, echo, o->f8);
    }
    if (o->f44 != 0) {
        if (o->f0 == 0)
            cur = in[0];
        else
            cur = in[1];
    } else {
        cur = o->f80;
        if (o->f48 != 0) {
            for (i = 0; i < o->f52; i++)
                band_level(o->f132, (const float *)in[i], o->f56[i].power, o->f56[i].smooth, o->f24, &o->f56[i].level, &o->f56[i].hold, o->f56[i].peaks, o->f56[i].floors, o->f4);
            channel_weights(o->f68, o->f52, o->f4, o->f56, rate, o->f64, o->f60, &o->f72);
            weighted_sum(o->f28, in, o->f80, o->f60, o->f4, o->f8);
        }
    }
    if (o->f36 == 2 && o->f40 == 1)
        rows = o->f84;
    else if (o->f36 == 2 || o->f44 == 0) {
        row_diff(o->f100, in, o->f28, o->f4);
        rows = o->f100;
    } else if (o->f0 == 0)
        rows = in + 1;
    else
        rows = in;
    canceller_step(p->f0, cur, rows, level, o->f116, o->f120, o->f124, o->f108, o->f112, o->f28 - 1, o->f128, o->f104, o->f4, o->f136);
    o->f128++;
    if (o->f128 == o->f104)
        o->f128 = 0;
    if (o->f132 <= 99999999)
        o->f132++;
    NOTIFY(2, 4, flags);
    NOTIFY(0, 6, o->f60[0]);
    NOTIFY(1, 6, o->f60[1]);
    return 0;
}
