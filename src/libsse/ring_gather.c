#include "sse.h"

void ring_gather(Complex *const *const a, Complex *const *const b, Complex *const dst, const int *const index, int d,
    const int n, const int rows)
{
    int i, j;

    for (j = 0; j < n; j++) {
        dst[j].re = 0.0f;
        dst[j].im = 0.0f;
    }
    for (i = 0; i < rows; i++) {
        const Complex *const x = a[d];
        const Complex *const y = b[i];

        for (j = 0; j < n; j++) {
            dst[j].re += x[index[j]].re * y[j].re - x[index[j]].im * y[j].im;
            dst[j].im += x[index[j]].im * y[j].re + x[index[j]].re * y[j].im;
        }
        if (d == 0)
            d = rows;
        d--;
    }
}
