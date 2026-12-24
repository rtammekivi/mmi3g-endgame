#include "sse.h"

typedef struct {
    char p0[128];
    float f128, f132;
    float f136, f140, f144, f148, f152;
    float w156, w160, w164, w168, w172;
    float f176, f180, f184, f188, f192, f196, f200, f204, f208, f212, f216;
} Cfg;

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define LIM(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

#define ABS(x) ((x) > 0.0f ? (x) : -(x))

void wind_detect(const Complex *a, const Complex *b, const Complex *c, float *gain, float over, float *level,
    float *step, const float *lim, short *hold, short inc, float *const *xh, float *const *yh, int *index,
    int from, const int to, const Cfg *o, char *mask)
{
    int n = 0, n1 = 0, n2 = 0, n3 = 0, n4 = 0, n5 = 0;
    int cur, old;
    char *const flags = mask;
    const float scale = o->f128;
    const float least = o->f132;
    const float k136 = o->f136;
    const float k140 = o->f140;
    const float k144 = o->f144;
    const float k148 = o->f148;
    const float k152 = o->f152;
    const float up = o->f176;
    const float down = o->f180;
    const float g = o->f184;
    const float h = 1.0f - g;
    int i, j, last;
    float *x, *y;
    float s;
    float t, p, q, r;

    if (*index == 0) {
        *index = 1;
        cur = 1;
        old = 0;
    } else {
        *index = 0;
        cur = 0;
        old = 1;
    }
    x = xh[cur];
    y = yh[cur];
    j = from;
    i = from;
    {
        t = lim[j] * scale;
        t = MAX(t, least);
        p = ABS(c[j].re) + ABS(c[j].im);
        p = MAX(p, t);
        q = ABS(a[j].re) + ABS(a[j].im);
        q = MAX(q, t);
        r = ABS(b[j].re) + ABS(b[j].im);
        if (r > t)
            n5 += k152 * q > r;
        x[i] = p;
        y[i] = q;
    }
    i++;
    j += 2;
    for (; j < to; j += 2, i++) {
        t = lim[j] * scale;
        t = MAX(t, least);
        p = ABS(c[j].re) + ABS(c[j].im);
        p = MAX(p, t);
        q = ABS(a[j].re) + ABS(a[j].im);
        q = MAX(q, t);
        r = ABS(b[j].re) + ABS(b[j].im);
        if (r > t)
            n5 += k152 * q > r;
        x[i] = x[i - 1] * h + p * g;
        y[i] = y[i - 1] * h + q * g;
    }
    last = i - 1;
    __asm__("");
    for (i = last; i >= from; i--) {
        x[i] = x[i + 1] * h + x[i] * g;
        y[i] = y[i + 1] * h + y[i] * g;
    }
    for (i = from; i <= last; i++) {
        flags[i] = 0;
        if (x[i] > up * xh[old][i] || y[i] > up * yh[old][i] || x[i] < down * xh[old][i] || y[i] < down * yh[old][i])
            flags[i] = 1;
    }
    for (i = from; i <= last; i++) {
        const float v = y[i] * 0.0316229984f;

        if (v > gain[i])
            gain[i] = v;
        else
            gain[i] *= o->f188;
    }
    for (i = from; i <= last; i++) {
        if (x[i] > gain[i] && !flags[i]) {
            r = y[i];
            t = x[i];
            if (t > k136 * r) {
                n1++;
                if (t > k140 * r) {
                    n2++;
                    n++;
                }
            }
            if (y[i] > k144 * x[i]) {
                n3++;
                n4 += y[i] > k148 * x[i];
            }
        }
    }
    if (n > 2)
        *level = -1.0f;
    *hold += inc;
    if (*hold > 32000)
        *hold = 32000;
    if (*level < 0.0f)
        *level += o->f196;
    else {
        s = o->w156 * n1 + o->w160 * n2 + o->w164 * n3 + o->w168 * n4 + o->w172 * n5;
        s = LIM(s, 0.0f, 5.0f);
        if (s > *level) {
            *level += o->f192 * (s - *level);
            if (s > 4.98f) {
                *hold = 0;
                *step = o->f216;
            }
        } else {
            if (s > 4.98f)
                *hold = 0;
            if (s > 1.0f) {
                *step -= o->f200;
                if (s > 3.0f)
                    *step -= o->f204;
                if (*step < o->f216)
                    *step = o->f216;
            } else {
                *step += o->f208;
                if (*step > o->f212)
                    *step = o->f212;
            }
            if (*hold > 220)
                *level -= *step * 128.0f;
            else
                *level -= *step;
            if (over > 0.75f)
                *level -= 2.0f * *step;
            if (*level < 0.0f)
                *level = 0.0f;
        }
    }
}
