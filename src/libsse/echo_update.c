#include "sse.h"

extern void blend_complex(Complex *, Complex *, Complex *, int, int, Complex *);
extern void mix_rows(Complex *, Complex *const *, int, int, int) __asm__("FUN_000147e8");
extern void complex_sub(Complex *, const Complex *, const Complex *, int);
extern void fill_float(Complex *, float, int);
extern void call_30dc0(Complex *, Complex *, Complex *, int, int);

void echo_update(Complex *const *const scratch, Complex *const echo, Complex *const *const diff,
    Complex *const *const weights, Complex *const *inputs, const float rate, const float share, const float floor,
    const unsigned char *flags, const int count, const int start, const int len, Complex *const work,
    Complex *const tmp)
{
    int i, k;
    float scale;
    const float gain = share * rate;

    for (i = 0; i < count; i++)
        blend_complex(scratch[i], inputs[i], weights[i], start, len, work);
    mix_rows(echo, scratch, count, start, len);
    for (i = 0; i < count; i++)
        complex_sub(diff[i], echo + start, scratch[i] + start, len);
    if (gain > 0.0f) {
        const unsigned char *const active = flags + start;
        Complex *const total = tmp;
        Complex *const step = tmp;

        for (i = 0; i < count; i++) {
            const Complex *const x = inputs[i] + start;
            const Complex *const err = diff[i];

            fill_float(step, 0.0f, len);
            for (k = 0; k < len; k++) {
                if (active[k]) {
                    scale = gain / (x[k].re * x[k].re + x[k].im * x[k].im + floor);
                    step[k].re = scale * err[k].re;
                    step[k].im = scale * err[k].im;
                }
            }
            call_30dc0(weights[i], step, inputs[i], start, len);
        }
        mix_rows(total, weights, count, 0, len);
        for (i = 0; i < count; i++) {
            Complex *const row = weights[i];

            complex_sub(row, row, total, len);
            for (k = 0; k < len; k++)
                row[k].re += 1.0f;
        }
    }
}
