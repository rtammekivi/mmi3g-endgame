#include "sse.h"

typedef struct {
    int f0;
    float *f4;
} Xf;

extern float g_a[] __asm__("d_0003d12c");
extern float g_b[] __asm__("d_0003d530");
extern int fn_312e8(float *p, int a, int n, float *t, float *u) __asm__("FUN_000312e8");
extern int fn_31060(float *p, int a, int n) __asm__("FUN_00031060");

void transform_copy(Xf *o, int n, float *in, float *out)
{
    unsigned i;
    unsigned half = (unsigned)n >> 1;
    float *p;

    StarRec_PAL_memcpy(o->f4, in, n << 2);
    fn_312e8(o->f4, -1, n, g_b, g_a);
    fn_31060(o->f4, -1, n);
    p = o->f4 - 1;
    i = 0;
    do {
        p++;
        *out++ = *p++;
        *out++ = *p;
        i++;
    } while (i <= half);
}
