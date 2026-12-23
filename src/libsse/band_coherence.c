#include "sse.h"
typedef struct {
    char pad0[56];
    float f56, f60, f64, f68, f72, f76;
} Settings;

void band_coherence(const Complex *a, const Complex *b, float *g, float *h, const float *w, const int from, const int to, const Settings *o)
{
    int i;
    int count = 0;
    float re = 0.0f, im = 0.0f, sa = 0.0f, sb = 0.0f, level = 0.0f, penalty = 0.0f, c = 0.0f;
    const float k0 = o->f56, k1 = o->f60, k2 = o->f68;
    float x, y, pa, pb, ai, ar, cr, ci;

    for (i = from; i <= to; i++) {
        ar = a[i].re;
        ai = a[i].im;
        pa = ar * ar + ai * ai;
        if (pa > k0 * w[i] * w[i]) {
            const float br = b[i].re, bi = b[i].im;
            const float pb = br * br + bi * bi;

            cr = br * ar + bi * ai;
            ci = bi * ar - br * ai;
            re += cr;
            im += ci;
            sa += pa;
            sb += pb;
            if (pa > pb * k1)
                penalty += k2;
            count++;
        }
    }
    if (count > 5) {
        x = sb * sa;
        if (1.0e-10f > x)
            x = 1.0e-10f;
        y = (re * re + im * im) / x;
        if (y > 1.0f)
            y = 1.0f;
        c = y - penalty;
        level = y;
    }
    if (o->f64 > c)
        c = o->f64;
    if (*g * o->f76 > level)
        *g *= o->f76;
    else
        *g = level;
    if (!(*h > -1.0f && c > 0.8f))
        *h = c * o->f72 + (1.0f - o->f72) * *h;
    else if (*h * o->f76 > c)
        *h = *h * o->f76;
    else
        *h = c > *h * 1.25f ? *h * 1.25f : c;
}
