#include "sse.h"
typedef struct {
    int f0;
    float f4;
    int f8;
} Point;

typedef struct {
    float f0;
    int f4, f8;
} Track;

typedef struct {
    Point f0[7];
    Track f84[3][7];
    float f336[3];
    int pad348[5];
    int f368, f372, f376;
    float f380, f384;
    int f388;
    float f392;
    short h396, h398, h400, h402, h404, h406, h408, h410, h412, h414;
    float *f416, *f420, *f424, *f428;
    int f432, f436, f440;
    void *f444;
    int f448, f452, f456;
    int pad460[19];
    Complex *f536;
} Obj;

extern void fill_float(float *p, float v, int n);
extern void adapt_params(Obj *o, float v);
extern void spectral_overlap(Complex *a, int n, int m, float *b, float *c, float *d, float *e, void *f);
static __inline__ float noise(unsigned *const seed)
{
    *seed = *seed * 0x7ff8a3ed + 0x2aa01d31;
    return (float)*seed * 4.65661287e-10f - 1.0f;
}

int noise_reset(Obj *o)
{
    int ret = 0;
    int i, j;
    unsigned seed;
    Complex *buf;
    float x, y;

    if (o == 0)
        ret = 0x102;
    else {
        buf = o->f536;
        seed = 0;
        o->f380 = 0.0f;
        o->f456 = 0;
        o->f392 = 0.0f;
        o->h412 = 0;
        o->h414 = 0;
        o->h410 = 0;
        o->h398 = 5000;
        o->f452 = 1;
        o->f384 = 140.0f;
        for (i = 0; i < 3; i++)
            o->f336[i] = 0.0f;
        StarRec_PAL_memset(o->f0, 0, sizeof(o->f0));
        for (i = 0; i < 7; i++)
            o->f0[i].f4 = 0.0f;
        StarRec_PAL_memset(o->f84, 0, sizeof(o->f84));
        for (i = 0; i < 3; i++)
            for (j = 0; j < 7; j++)
                o->f84[i][j].f0 = 0.0f;
        fill_float(o->f420, 0.0f, o->f372 + 1);
        fill_float(o->f424, 0.0f, o->f372 + 1);
        for (i = 0; i < 3; i++) {
            buf[0].re = 0.0f;
            buf[0].im = 0.0f;
            for (j = 1; j < o->f368; j++) {
                x = noise(&seed);
                y = noise(&seed);
                buf[j].re = x * 32767.0f;
                buf[j].im = y * 32767.0f;
            }
            spectral_overlap(buf, o->f368, o->f372 + 1, o->f416, o->f428, o->f420, o->f424, o->f444);
        }
        adapt_params(o, 2500.0f);
    }
    return ret;
}
