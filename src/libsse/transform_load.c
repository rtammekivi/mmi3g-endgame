#include "sse.h"

typedef struct {
    int f0;
    float *f4;
} Xf;

extern float g_a[] __asm__("d_0003d12c");
extern float g_b[] __asm__("d_0003d530");
extern int fn_312e8(float *p, int a, int n, float *t, float *u) __asm__("FUN_000312e8");
extern int fn_31060(float *p, int a, int n) __asm__("FUN_00031060");

void transform_load(Xf *o, int n, float *in, unsigned char *out)
{
    unsigned i;
    unsigned half = (unsigned)n >> 1;
    float *p = o->f4;

    i = 0;
    do {
        *p++ = in[0];
        *p++ = in[1];
        in += 2;
        i++;
    } while (i <= half);
    fn_31060(o->f4, 1, n);
    fn_312e8(o->f4, 1, n, g_b, g_a);
    StarRec_PAL_memcpy(out, o->f4, n << 2);
}
