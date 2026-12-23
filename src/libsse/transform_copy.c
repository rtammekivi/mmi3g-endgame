#include "sse.h"

typedef struct {
    int f0;
    float *f4;
} Xf;

extern float g_a[] __asm__("d_0003d12c");
extern float g_b[] __asm__("d_0003d530");
extern int fft(float *p, int a, int n, float *t, float *u);
extern int real_transform(float *p, int a, int n);

void transform_copy(Xf *o, int n, float *in, float *out)
{
    unsigned i;
    unsigned half = (unsigned)n >> 1;
    float *p;

    StarRec_PAL_memcpy(o->f4, in, n << 2);
    fft(o->f4, -1, n, g_b, g_a);
    real_transform(o->f4, -1, n);
    p = o->f4 - 1;
    i = 0;
    do {
        p++;
        *out++ = *p++;
        *out++ = *p;
        i++;
    } while (i <= half);
}
