#include "sse.h"

extern void fill_float(Complex *p, float v, int n);
extern void complex_mac_conj(Complex *const dst, const Complex *const a, const Complex *const b, const int n);

void ring_adapt(Complex *const *const ring, Complex *const *const dst, const Complex *const src, Complex *const tmp,
    const float *level, const float *floor, const float *gain, const float *weight, int d, const int n, const int rows)
{
    int i, j;
    float t;

    fill_float(tmp, 0.0f, n);
    for (i = 0; i < n; i++)
        if (level[i] > 2.0f * floor[i]) {
            t = weight[i] * gain[i];
            tmp[i].re = src[i].re * t;
            tmp[i].im = t * src[i].im;
        }
    for (j = 0; j < rows; j++) {
        complex_mac_conj(dst[j], tmp, ring[d], n);
        if (d == 0)
            d = rows;
        d--;
    }
}
