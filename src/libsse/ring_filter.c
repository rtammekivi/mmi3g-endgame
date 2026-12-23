#include "sse.h"

extern void fill_float(Complex *p, float v, int n);
extern void complex_mac(Complex *const dst, const Complex *const a, const Complex *const b, const int n);

void ring_filter(Complex *const *const a, Complex *const *const b, Complex *const dst, const int start, const int len,
    const int n)
{
    int i;
    int d = start;

    fill_float(dst, 0.0f, len);
    for (i = 0; i < n; i++) {
        complex_mac(dst, a[d], b[i], len);
        if (d == 0)
            d = n;
        d--;
    }
}
