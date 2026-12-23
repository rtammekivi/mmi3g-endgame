#include "sse.h"

typedef struct {
    int rows;
    int f4;
    float ratio;
    float floorRatio;
} CorrectParams;

void ring_correct(Complex *const *const ring, Complex *const *const dst, const Complex *const error,
    const float *const power, const float *level, const float *floor, const float *noise, const float *step,
    const int *index, int cur, const int n, const CorrectParams *o)
{
    Complex tmp[10];
    int i, j, k;
    int rows = o->rows;
    const float ratio = o->ratio;
    const float floorRatio = o->floorRatio;

    for (j = 0; j < n; j++) {
        k = index[j];
        if (level[k] > noise[k] * ratio || power[k] > floor[k] * floorRatio) {
            tmp[j].re = step[k] * error[j].re;
            tmp[j].im = step[k] * error[j].im;
        } else {
            tmp[j].im = 0.0f;
            tmp[j].re = 0.0f;
        }
    }
    for (i = 0; i < rows; i++) {
        const Complex *const x = ring[cur];
        Complex *const y = dst[i];

        for (j = 0; j < n; j++) {
            k = index[j];
            y[j].re += tmp[j].re * x[k].re + tmp[j].im * x[k].im;
            y[j].im += tmp[j].im * x[k].re - tmp[j].re * x[k].im;
        }
        if (cur == 0)
            cur = rows;
        cur--;
    }
}
