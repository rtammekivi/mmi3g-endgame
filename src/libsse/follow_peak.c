#include "sse.h"

void follow_peak(Complex *const *const rows, const int start, const int limit, const int count, int *const pos, const int n,
    float *const val, const float gain)
{
    int i, k;
    int p = *pos;
    float v = *val;
    int best;
    float max;
    float x, y, ax, t, d;

    for (i = 0; i < count; i++) {
        p++;
        if (p >= limit)
            p = start;
        best = 0;
        max = 0.0f;
        for (k = 0; k < n; k++) {
            x = rows[k][p].re;
            y = rows[k][p].im;
            if (x > 0.0f)
                ax = x;
            else
                ax = -x;
            t = y > 0.0f ? ax + y : ax - y;
            if (t > max) {
                max = t;
                best = k;
            }
        }
        d = (float)best - v;
        if (d < -1.0e-15f || d > 1.0e-15f)
            v += d * gain;
    }
    *pos = p;
    *val = v;
}
