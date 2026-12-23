#include "sse.h"
extern void mag2_sum(float *acc, const Complex *src, int n);
extern void complex_scale(Complex *, const Complex *, int, float);
void equalize_channels(Complex **dst, Complex **src, float **gain, float **power, float level, float *rate, int *count, const unsigned short *edges, const int n)
{
    float tmp[4];
    float g;
    float lo, hi, sum;
    int i, b;

    if (level > 10.0f) {
        if (*count > 19)
            *rate = 0.002f;
        else {
            *rate = 0.04f;
            (*count)++;
        }
    } else
        *rate = 0.0f;
    hi = 1.0f + *rate * 0.1f;
    lo = 1.0f - *rate * 0.1f;
    for (b = 0; b < 5; b++) {
        sum = 0.0f;
        for (i = 0; i < n; i++) {
            const int from = edges[b];

            g = 0.0f;
            mag2_sum(&g, src[i] + from, edges[b + 1] - edges[b]);
            power[i][b] += (g - power[i][b]) * 0.5f + 1.0e-15f;
            g = gain[i][b];
            tmp[i] = power[i][b] * g * g;
            sum += tmp[i];
        }
        sum /= n;
        {
            float total = 0.0f;

            for (i = 0; i < n; i++) {
                if (tmp[i] > sum)
                    g = gain[i][b] * lo;
                else
                    g = gain[i][b] * hi;
                g = 0.4f > g ? 0.4f : g > 2.5f ? 2.5f : g;
                gain[i][b] = g;
                total += g;
            }
            g = 1.0f - total / n;
        }
        for (i = 0; i < n; i++)
            gain[i][b] += g;
    }
    for (i = 0; i < n; i++) {
        Complex *const d = dst[i];
        const Complex *const s = src[i];

        for (b = 0; b < 5; b++) {
            g = gain[i][b];
            if (edges[b + 1] - edges[b] <= 31) {
                int k;

                for (k = edges[b]; k < edges[b + 1]; k++) {
                    d[k].re = s[k].re * g;
                    d[k].im = s[k].im * g;
                }
            } else
                complex_scale(d + edges[b], s + edges[b], edges[b + 1] - edges[b], g);
        }
    }
}
