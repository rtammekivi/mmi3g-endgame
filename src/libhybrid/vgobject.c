#include "vgi.h"

extern const int vgiSegmentCoords[] __asm__("d_00049918") __attribute__((visibility("hidden")));

VGIPaint *vgiPaintObject(VGPaint paint)
{
    return ((VGIPaintRef *)paint)->paint;
}

VGIImageRef *vgiPaintImage(void *p)
{
    return ((VGIPaint *)p)->unk08;
}

int vgiPathCoordCount(const char *segs, int n)
{
    int s = 0;
    int i;
    for (i = 0; i < n; i++)
        s += vgiSegmentCoords[(segs[i] & 0x1e) >> 1];
    return s;
}

static __inline__ float vgiLerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

float vgiQuadAt(float a, float b, float c, float t)
{
    float ab = vgiLerp(a, b, t);
    float bc = vgiLerp(b, c, t);
    return vgiLerp(ab, bc, t);
}

float vgiCubicAt(float a, float b, float c, float d, float t)
{
    float ab = vgiLerp(a, b, t);
    float bc = vgiLerp(b, c, t);
    float cd = vgiLerp(c, d, t);
    float abc = vgiLerp(ab, bc, t);
    float bcd = vgiLerp(bc, cd, t);
    return vgiLerp(abc, bcd, t);
}
