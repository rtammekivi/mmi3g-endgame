#include "sse.h"

#define ABS(x) ((x) > 0.0f ? (x) : -(x))

void follow_mag(const Complex *const src, float *const dst, const float up, const int n, const float down)
{
    int i;

    for (i = 0; i < n; i++) {
        const float d = ABS(src[i].re) + ABS(src[i].im) - dst[i];

        if (d > 1.0e-15f)
            dst[i] += d * up;
        else if (d < -1.0e-15f)
            dst[i] += d * down;
    }
}
