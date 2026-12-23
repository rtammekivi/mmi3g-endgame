#include "sse.h"

extern void copy_complex(Complex *dst, const Complex *src, int n);
extern void complex_sub(Complex *const dst, const Complex *const a, const Complex *const b, const int n);

void gather_diff(const Complex *const a, const Complex *const b, const Complex *const c, Complex *diff, Complex *dst,
    const int n, const int total, const int *index, const int count)
{
    int i;
    const int rest = total - n;

    complex_sub(diff, a, b, n);
    if (rest > 0)
        copy_complex(diff + n, a + n, rest);
    diff->re = 0.0f;
    diff->im = 0.0f;
    for (i = 0; i < count; i++) {
        dst[i].re = a[index[i]].re - c[i].re;
        dst[i].im = a[index[i]].im - c[i].im;
    }
}
