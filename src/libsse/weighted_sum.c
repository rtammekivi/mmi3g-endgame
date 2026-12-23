#include "sse.h"

extern void fill_float(Complex *p, float v, int n);
extern void copy_complex(Complex *dst, const Complex *src, int n);

void weighted_sum(const int rows, Complex *const *const src, Complex *const dst, float *const *const weight, const int n,
    const int total)
{
    int i, j;
    const int rest = total - n;

    fill_float(dst, 0.0f, n);
    for (i = 0; i < rows; i++) {
        const float *const w = weight[i];
        const Complex *const s = src[i];

        for (j = 0; j < n; j++) {
            dst[j].re += w[j] * s[j].re;
            dst[j].im += w[j] * s[j].im;
        }
    }
    if (rest > 0)
        copy_complex(dst + n, src[0] + n, rest);
}
