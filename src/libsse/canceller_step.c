#include "sse.h"
extern double sqrt(double x);
extern void copy_complex(Complex *dst, const Complex *src, int n);
extern void fill_float(Complex *p, float v, int n);
extern void fill_one(float *p, float v, int n);
extern void ring_mac(Complex *acc, Complex *const *hist, Complex *const *coef, int pos, int size, int n);
extern void ring_mac_conj(Complex *const *coef, const Complex *err, Complex *const *hist, int pos, int size, int n);
extern void complex_sub(Complex *dst, const Complex *a, const Complex *b, int n);
extern void vec_mag2_acc(float *dst, const Complex *src, int n);
extern void complex_scale(Complex *dst, const Complex *src, float k, int n);
void canceller_step(Complex *out, const Complex *in, Complex *const *rows, Complex *const *const *hist, float rate, const float share, const float limit, const float decay, Complex *const *const *coef, const int channels, const int pos, const int size, const int n, Complex *const tmp)
{
    Complex *const acc = tmp;
    float *const power = (float *)(tmp + n);
    int i, j, k, m;

    for (i = 0; i < channels; i++)
        copy_complex(hist[i][pos], rows[i], n);
    fill_float(acc, 0.0f, n);
    for (i = 0; i < channels; i++)
        ring_mac(acc, hist[i], coef[i], pos, size, n);
    complex_sub(out, in, acc, n);
    if (rate > 0.0f) {
        rate *= share;
        fill_one(power, 0.0f, n);
        for (i = 0; i < channels; i++)
            for (j = 0; j < size; j++)
                vec_mag2_acc(power, hist[i][j], n);
        for (m = 0; m < n; m++)
            power[m] = rate / (power[m] + 1.0f);
        for (m = 0; m < n; m++) {
            const float g = power[m];

            tmp[m].re = out[m].re * g;
            tmp[m].im = g * out[m].im;
        }
        for (i = 0; i < channels; i++)
            ring_mac_conj(coef[i], tmp, hist[i], pos, size, n);
        for (k = 0; k < n; k++) {
            float sum = 0.0f;

            for (i = 0; i < channels; i++) {
                Complex *const *row = coef[i];

                for (j = 0; j < size; j++)
                    sum += row[j][k].re * row[j][k].re + row[j][k].im * row[j][k].im;
            }
            if (sum > limit) {
                const float g = sqrt(limit / sum);

                for (i = 0; i < channels; i++) {
                    Complex *const *row = coef[i];

                    for (j = 0; j < size; j++) {
                        row[j][k].re *= g;
                        row[j][k].im *= g;
                    }
                }
            }
        }
    } else for (i = 0; i < channels; i++)
            for (j = 0; j < size; j++)
                complex_scale(coef[i][j], coef[i][j], decay, n);
}
