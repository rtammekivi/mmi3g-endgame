#include "sse.h"
extern void fill_one(float *p, float v, int n);
extern void vec_mag2(float *out, const Complex *in, int n);
extern void vec_sum(float *out, const float *in, int n);
void smooth_gains(Complex **rows, const Complex *ref, float *gain, float *power, float level, float slope, float coef, float *spread, int low, int high, int frames, float *mean, int channels, int size, float *work)
{
    int lo;
    int hi;
    unsigned short age;
    int n, bins;
    float *dist;
    int count, pairs;
    int i, j, k;
    float *p, *q;
    float s, x;

    hi = high;
    n = channels;
    bins = size;
    age = frames;
    count = hi - low + 1;
    pairs = 0;
    dist = work;
    fill_one(dist, 0.0f, count);
    for (i = 1; i < n; i++) {
        const Complex *const a = rows[i] + low;

        for (j = 0; j < i; j++) {
            const Complex *b;

            pairs++;
            b = rows[j] + low;
            for (k = 0; k < count; k++) {
                const float re = b[k].re - a[k].re, im = b[k].im - a[k].im;

                dist[k] = dist[k] + re * re + im * im;
            }
        }
    }
    for (j = 0; j < count; j++)
        spread[j] += (dist[j] * gain[j] - spread[j]) * 0.5f + 1e-15f;
    vec_mag2(dist, ref + low, count);
    x = (float)(unsigned)pairs;
    for (j = 0; j < count; j++)
        power[j] += (dist[j] * x - power[j]) * 0.5f + 1e-15f;
    p = work + low;
    for (j = 0; j < count; j++)
        p[j] = power[j] / (spread[j] + 1.0f);
    p = work;
    x = p[low];
    for (j = 0; j < low; j++)
        p[j] = x;
    x = p[hi];
    for (j = hi + 1; j < bins; j++)
        p[j] = x;
    lo = low;
    p = work + lo;
    *mean = 0.0f;
    vec_sum(mean, p, count);
    *mean = *mean / (float)count;
    if (age < 60)
        s = age < 30 ? 0.3f : 0.1f;
    else if (level < 0.1f)
        s = 0.0f;
    else {
        x = level < 1.0f ? level : 1.0f;
        s = slope * x * x;
    }
    for (j = 0; j < count; j++) {
        float w = (p[-2] + p[2]) * 0.0833f + (p[-1] + p[1]) * 0.25f + p[0] * 0.3333f;

        p++;
        w = w < 0.8f ? 0.8f : w > 1.2f ? 1.2f : w;
        gain[j] *= (w - 1.0f) * s + 1.0f;
    }
    s *= coef;
    q = gain + count - 2;
    for (j = count; --j > 0;) {
        q[0] += (q[1] - q[0]) * s;
        q--;
    }
    q = gain;
    for (j = 0; j < count - 1; j++) {
        q[1] += (q[0] - q[1]) * s;
        q++;
    }
}
