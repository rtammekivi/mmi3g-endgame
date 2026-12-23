#include "sse.h"

extern void copy_complex(Complex *dst, const Complex *src, int n);
extern void vec_mag2_acc(float *dst, const Complex *src, int n);

void power_update(const Complex *const src, Complex *const *const rows, float *const power, float *const inverse, int *pos,
    const int cur, const int n, const int count, const int invert)
{
    int i, j;
    float s, t;
    Complex *const row = rows[cur];

    for (i = 0; i < n; i++) {
        s = row[i].re * row[i].re + row[i].im * row[i].im;
        power[i] -= s;
    }
    copy_complex(row, src, n);
    vec_mag2_acc(power, row, n);
    i = *pos - 1;
    if (i < 0 || i >= n)
        i = n - 1;
    *pos = i;
    s = 0.0f;
    for (j = 0; j < count; j++)
        s += rows[j][i].re * rows[j][i].re + rows[j][i].im * rows[j][i].im;
    power[i] = s;
    if (invert)
        for (i = 0; i < n; i++) {
            t = power[i];
            if (t < 1.0f)
                inverse[i] = 0.0f;
            else
                inverse[i] = 1.0f / t;
        }
}
