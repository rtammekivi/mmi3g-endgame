#include "level_math.h"

void channel_balance(short lo, short hi, const float *left, const float *left_floor, const float *right,
                     const float *right_floor, float *state, float *gain_left, float *gain_right,
                     char *active, float ratio)
{
    int i;
    short count = 0;
    short left_count = 0;
    float level = 0.0f;
    float l, r;
    float d;

    for (i = lo; i < hi; i++) {
        active[i] = 0;
        l = left[i];
        r = right[i];
        if (l > left_floor[i] * ratio)
            active[i] = 1;
        else if (r > right_floor[i] * ratio)
            active[i] = 1;
        else
            continue;
        count++;
        if (l > r)
            left_count++;
    }
    if (count > 20) {
        int percent = left_count * 100 / count;
        float sum_left = 0.0f;
        float sum_right = 0.0f;
        int used = 0;

        for (i = lo; i < hi; i++) {
            if (active[i]) {
                l = left[i];
                r = right[i];
                if (percent > 66 ? l > 2.0f * r : percent > 32 || r > 2.0f * l) {
                    sum_left += l;
                    used++;
                    sum_right += r;
                }
            }
        }
        if (used > 10) {
            level = sum_right / sum_left;
            if (level > 0.001f) {
                FloatBits u;
                short n;

                u.f = level;
                n = (short)(((u.s.hi & 0x7f80) >> 7) - 126);
                u.s.hi = (u.s.hi & 0x807f) | 0x3f00;
                level = (float)n * 301.03f - 808.53564f + (1228.801f - 422.2186f * u.f) * u.f;
            } else
                level = -3000.0f;
            level *= 0.01f;
            level = level < -12.0f ? -12.0f : level > 12.0f ? 12.0f : level;
        }
    }
    d = (level - *state) * 0.2f;
    if (d < -1.0e-15f || d > 1.0e-15f)
        *state += d;
    {
        float v = 1.0f;
        float x = *state + 1.0f;

        if (x < 0.0f)
            v = 1.0f - x;
        *gain_left = v;
        x = *state - 1.0f;
        v = x > 0.0f ? 1.0f + x : 1.0f;
        *gain_right = v;
    }
}
