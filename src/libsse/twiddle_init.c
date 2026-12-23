#include "sse.h"

extern const float g_sin[] __asm__("d_0003d12c");

void twiddle_init(Complex *dst, const int bin, const int size, const int n)
{
    int i, idx;
    int step = 1;
    unsigned len = 256;

    while (len > size) {
        len >>= 1;
        step *= 2;
    }
    step *= bin;
    for (i = 0; i < n; i++) {
        idx = step * i;
        dst[i].im = g_sin[idx & 255] * (float)(1 - ((idx & 256) >> 7));
        idx += 128;
        dst[i].re = g_sin[idx & 255] * (float)(1 - ((idx & 256) >> 7));
    }
}
