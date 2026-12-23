#include "level_math.h"

void vec_log(const float *const src, float *const dst, const int n)
{
    int i;
    float x;
    FloatBits u;
    short e;

    for (i = 0; i < n; i++) {
        x = src[i];
        if (x > 0.001f) {
            u.f = x;
            e = (short)(((u.s.hi & 0x7f80) >> 7) - 126);
            u.s.hi = (u.s.hi & 0x807f) | 0x3f00;
            dst[i] = (float)e * 301.03f - 808.53564f + (1228.801f - 422.2186f * u.f) * u.f;
        } else
            dst[i] = -3000.0f;
    }
}
