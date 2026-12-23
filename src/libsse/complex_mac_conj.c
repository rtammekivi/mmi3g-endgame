#include "sse.h"

void complex_mac_conj(Complex *const dst, const Complex *const a, const Complex *const b, const int n)
{
    int i;

    for (i = 0; i < n; i++) {
        dst[i].re += a[i].re * b[i].re + a[i].im * b[i].im;
        dst[i].im += b[i].re * a[i].im - a[i].re * b[i].im;
    }
}
