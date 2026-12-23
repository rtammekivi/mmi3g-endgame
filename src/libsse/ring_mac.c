#include "sse.h"

extern void complex_mac(Complex *const dst, const Complex *const a, const Complex *const b, const int n);

void ring_mac(Complex *const dst, Complex *const *const a, Complex *const *const b, const int start, const int n, const int len)
{
    int i;
    int d = start;

    for (i = 0; i < n; i++) {
        complex_mac(dst, a[d], b[i], len);
        if (d == 0)
            d = n;
        d--;
    }
}
