#include "sse.h"
#include "level_math.h"

extern double sqrt(double);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) > (b) ? (b) : (a))
static __inline__ void ratio_to(const float x, float *r)
{
    FloatBits u;
    short n;

    *r = 1.0f;
    if (x != 0.0f) {
        u.f = x * 0.1660964f;
        n = (short)u.f;
        if (u.f < 0.0f) {
            n = n - 1;
        }
        u.f -= n;
        u.f = (0.34270835f * u.f + 0.6520217f) * u.f + 1.0023915f;
        u.s.hi = (u.s.hi & 0x407f) | ((n + 127) << 7);
        *r = u.f;
    }
}

void FUN_00017b60(const unsigned frames, const int k, int off, const int n, const float a, float g, const float over,
                  const float b, float db, int hold, int *cnt, const int on, const int flag, Complex *c,
                  const float *lim, const float *tab, float *w)
{
    int i;
    float x, d;
    const int m = n >= 18 ? n : 18;
    float *const w1 = w;
    float *const w2 = w1 + off;
    float *const w3 = w2 + off;

    if (on > 0 && k > 0 && frames > 15) {
        for (i = 0; i <= m; i++) {
            w1[i] = (float)sqrt(c[i].re * c[i].re + c[i].im * c[i].im);
            d = lim[i] * over;
            w2[i] = MIN(d, w1[i]);
        }
        ratio_to(db, &d);
        g = MAX(g, d);
        if (k > 1) {
            if (flag == 0 && b > a) {
                *cnt = hold;
            }
            if (*cnt > 0) {
                --*cnt;
                if (flag == 0) {
                    for (i = 0; i <= 18; i++) {
                        float v = tab[i] * g, q;
                        d = (float)(i - 7) * 0.0833333358f;
                        d = MAX(d, 0.0f);
                        q = w2[i];
                        v += (q - v) * d;
                        w2[i] = MIN(v, q);
                    }
                }
            }
        }
        if (k > 2) {
            w3[0] = w2[0];
            w3[1] = w2[1];
            for (i = 2; i <= 13; i++) {
                w3[i] = w3[i - 1] * 0.6f + w2[i] * 0.4f;
            }
            for (i = 12; i > 0; i--) {
                w3[i] += (w3[i + 1] - w3[i]) * 0.6f;
            }
            if (w3[1] > w3[7] * 0.7f) {
                for (i = 0; i <= 7; i++) {
                    const float v = tab[i];
                    d = ((float)i * 0.2f + -0.5f) * g;
                    d = MAX(d, 1.0f);
                    w2[i] = MIN(v * d, w2[i]);
                }
            }
        }
        for (i = 0; i <= n; i++) {
            if (w2[i] < w1[i]) {
                x = w2[i] / (w1[i] + 1.0e-7f);
                c[i].re *= x;
                c[i].im *= x;
            }
        }
    }
}
