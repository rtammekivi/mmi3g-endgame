#include "level_math.h"

typedef struct {
    short from, to;
    short center;
    float *w;
} Band;

static inline float log_poly(const float x)
{
    FloatBits u;
    short n;

    u.f = x;
    n = (short)(((u.s.hi & 0x7f80) >> 7) - 126);
    u.s.hi = (u.s.hi & 0x807f) | 0x3f00;
    return (float)n * 301.03f - 808.53564f + (1228.801f - 422.2186f * u.f) * u.f;
}

static inline float exp_poly(const float x)
{
    float y, w;
    FloatBits u;
    short n;
    float r = 1.0f;

    if (x != 0.0f) {
        y = x * 0.1660964f;
        u.f = y;
        n = (short)y;
        if (y < 0.0f)
            n = n - 1;
        u.f -= n;
        w = u.f;
        u.f = (0.34270835f * w + 0.6520217f) * w + 1.0023915f;
        u.s.hi = (u.s.hi & 0x407f) | ((n + 127) << 7);
        r = u.f;
    }
    return r;
}

void band_filter_init(short lo, short mid, short hi, Band *t, short d, short e, float top, float base)
{
    const short n = mid - lo + 1, m = hi - lo + 1;
    float a, b, x, step, scale;

    x = (float)d * 0.0014f + 1.0f;
    if (x > 0.001f)
        a = log_poly(x);
    else
        a = -3000.0f;
    a *= 0.01f;
    x = (float)e * 0.0014f + 1.0f;
    if (x > 0.001f)
        b = log_poly(x);
    else
        b = -3000.0f;
    b *= 0.01f;
    step = (a - b) / (float)(n + 1);
    scale = (float)m / (float)d;
    int i, j, k;
    short prev;

    for (j = 0; j < n; j++) {
        const float z = ((float)(j + 1) * step + b) * 2.0f;
        const float r = exp_poly(z) - 1.0f;
        t[j].center = (short)(r * 700.0f * scale + 0.5f);
    }
    prev = 0;
    for (i = 0; i < n; i++) {
        const short next = i == n - 1 ? hi - lo : t[i + 1].center;
        const short c = t[i].center;
        float *const w = t[i].w;

        w[c] = top;
        if (c > prev) {
            const float s = (top - base) / (float)(c - prev);

            for (k = prev; k < c; k++)
                w[k] = (float)(k - prev) * s + base;
        }
        if (next > c) {
            const float s = (top - base) / (float)(next - c);

            for (k = c + 1; k <= next; k++)
                w[k] = top - (float)(k - c) * s;
        }
        t[i].from = prev;
        t[i].to = next;
        prev = c;
    }
}
