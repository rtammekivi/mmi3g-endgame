#include "sse.h"

void complex_sub(Complex *const dst, const Complex *const a, const Complex *const b, const int n)
{
    int i;

    for (i = 0; i < n; i++) {
        dst[i].re = a[i].re - b[i].re;
        dst[i].im = a[i].im - b[i].im;
    }
}
