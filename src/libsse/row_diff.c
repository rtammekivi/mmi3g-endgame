#include "sse.h"

extern void complex_sub(Complex *const dst, const Complex *const a, const Complex *const b, const int n);

void row_diff(Complex *const *const dst, Complex *const *const src, const int n, const int len)
{
    int i;

    for (i = 0; i < n - 1; i++)
        complex_sub(dst[i], src[i], src[i + 1], len);
}
