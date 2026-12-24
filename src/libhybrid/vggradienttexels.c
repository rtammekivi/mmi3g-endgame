#include <string.h>
#include "vgi.h"

typedef union HGFloatBits {
    float f;
    int i;
} HGFloatBits;

typedef struct VGIGradient {
    int unk00[2];
    int mode;
} VGIGradient;

typedef struct VGITexelSpan {
    char *texels;
    int count;
    const unsigned short *ramp;
} VGITexelSpan;

extern int hgFrac(int x) __attribute__((const));
extern int hgBitsToFixed(int x, int shift);
extern VGIColor16 vgiTexelMip(const unsigned short *row, int u, int n, int level, unsigned short t, int mode, int border);

static __inline__ int hgBits(float v)
{
    HGFloatBits u;

    u.f = v;
    return u.i;
}

static __inline__ float hgFraction(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFrac(u.i);
    return u.f;
}

static __inline__ int hgLog2(float v, int bias)
{
    if (v > 0.0f) {
        int x = hgBits(v) - 0x3f800000;
        int y = x + bias;
        if (y <= 0)
            y = 0;
        return y;
    }
    return 0;
}

void vgiGradientTexels(void *unused, const VGIGradient *g, VGITexelSpan *span)
{
    char *texels = span->texels;
    const unsigned short *ramp = span->ramp;
    int i;

    for (i = 0; i < span->count; i++) {
        int lod = hgLog2(((float *)(texels + i * 8))[0], 0x8000000) >> 1;
        int level = lod >> 23;

        if (level > 7) {
            if (g->mode == 0x1c00)
                memcpy(texels + i * 8, (const char *)ramp + 2040, 8);
            else
                memcpy(texels + i * 8, (const char *)ramp + 4080, 8);
        } else {
            float t = ((float *)(texels + i * 8))[1];
            unsigned short frac;
            int n, u, shift;

            if (g->mode == 0x1c01) {
                t = hgFraction(t);
            } else if (g->mode == 0x1c02) {
                t = hgFraction(t * 0.5f);
                t += t;
            }
            frac = (unsigned)(lod << 9) >> 18;
            n = 1 << (8 - level);
            shift = 22 - level;
            u = hgBitsToFixed(hgBits(t), shift);
            *(VGIColor16 *)(texels + i * 8) = vgiTexelMip(ramp, u, n, level, frac, g->mode, 0);
        }
    }
}
