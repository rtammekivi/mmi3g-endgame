#include "sse.h"

extern void blend_complex(Complex *, Complex *, Complex *, int, int, Complex *);
extern void complex_sub(Complex *, const Complex *, const Complex *, int);
extern void fill_float(Complex *, float, int);
extern void call_30dc0(Complex *, Complex *, Complex *, int, int);

void cross_update(Complex *const *const scratch, Complex *const *const diff, Complex *const *const weights,
    Complex *const *inputs, const float rate, const float share, const float floor, const int ref,
    const unsigned char *flags, const int count, const int start, const int len, Complex *const work, Complex *tmp)
{
    int i, j, k;
    float scale;
    const float gain = share * rate;

    for (i = 0; i < count - 1; i++)
        blend_complex(scratch[i], inputs[ref], weights[i], start, len, work);
    for (i = 0, j = 0; j < count - 1; j++) {
        if (i == ref)
            i++;
        complex_sub(diff[j], inputs[i] + start, scratch[j] + start, len);
        i++;
    }
    if (gain > 0.0f) {
        const unsigned char *const active = flags + start;
        Complex *const step = tmp;

        for (i = 0; i < count - 1; i++) {
            Complex *const x = inputs[ref] + start;
            Complex *const err = diff[i];

            fill_float(step, 0.0f, len);
            for (k = 0; k < len; k++) {
                if (active[k]) {
                    scale = gain / (x[k].re * x[k].re + x[k].im * x[k].im + floor);
                    step[k].re = scale * err[k].re;
                    step[k].im = scale * err[k].im;
                }
            }
            call_30dc0(weights[i], step, inputs[ref], start, len);
        }
    }
}
