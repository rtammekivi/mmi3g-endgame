#include "sse.h"
extern void complex_scale(Complex *dst, const Complex *src, int n, float k);
static __inline__ void overlap(Complex *out, Complex *b, Complex *a, int n, const Complex *d)
{
    int i;
    float x, y, re, im, c, s;

    for (i = 0; i < n; i++) {
        c = d[i].re;
        s = d[i].im;
        x = out[i].re;
        y = out[i].im;
        re = x * c - y * s;
        im = y * c + x * s;
        x = b[i].re;
        y = b[i].im;
        out[i].re += a[i].re + x;
        out[i].im += a[i].im + y;
        a[i].re = x * c - y * s;
        a[i].im = y * c + x * s;
        b[i].re = re;
        b[i].im = im;
    }
}

void spectral_overlap(const Complex *in, int unused, int n, float *p, const float *w, Complex *b, Complex *a, const Complex *d)
{
    float *const start = p;
    const int len = n;
    const float w0 = w[0], w1 = w[1], w2 = w[2];
    int i;
    float x, y, re, im;

    n -= 4;
    p[0] = (in[0].re * w1 + in[0].im * w2) * 0.001953f;
    p[1] = 0.0f;
    p += 2;
    p[0] = in[0].re * w0;
    re = in[0].re;
    p[1] = in[0].im * w0;
    p += 2;
    *p++ = re * w1 - w2 * (x = in[0].im) + (in[1].re * w1 + w2 * (y = in[1].im));
    *p++ = x * w1 + in[0].re * w2 + (y * w1 - in[1].re * w2);
    if (n != (n >> 1) * 2)
        n--;
    for (i = 0; i < n; i += 2) {
        float u, v, z;

        *p++ = in[1].re * w0;
        z = in[1].re;
        *p++ = in[1].im * w0;
        z += in[2].re;
        v = in[2].im;
        u = in[1].im;
        *p++ = z * w1 - (u - v) * w2;
        *p++ = (u + v) * w1 + (in[1].re - in[2].re) * w2;
        in++;
    }
    if (n != len - 4) {
        *p++ = in[1].re * w0;
        *p++ = w0 * in[1].im;
        in++;
    }
    *p++ = in[0].re * w1 - in[0].im * w2 + (w1 * in[1].re + w2 * in[1].im);
    *p = 0.0f;
    complex_scale((Complex *)start, (Complex *)start, len, 1.334f);
    overlap((Complex *)start, b, a, len, d);
}
