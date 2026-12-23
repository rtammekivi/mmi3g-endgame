#include "level_math.h"

void vec_exp(const float *const src, float *const dst, const int n)
{
    int i;

    for (i = 0; i < n; i++) {
        FloatBits u;
        short e;

        u.f = src[i] * 0.0016609641f;
        e = (short)u.f;
        if (u.f < 0.0f)
            e = e - 1;
        u.f -= e;
        u.f = (0.34270835f * u.f + 0.6520217f) * u.f + 1.0023915f;
        u.s.hi = (u.s.hi & 0x407f) | ((e + 127) << 7);
        dst[i] = u.f;
    }
}
