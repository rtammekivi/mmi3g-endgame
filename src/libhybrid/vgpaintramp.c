#include "vgi.h"

typedef struct VGIStop {
    float offset;
    float r;
    float g;
    float b;
    float a;
} VGIStop;

typedef struct VGIRampStops {
    VGIColor16 ramp[460];
    VGIColor16 colors[34];
    float offsets[34];
} VGIRampStops;

typedef struct VGIGradient {
    int unk00[3];
    VGIStop *stops;
    int premultiplied;
    int unk14;
    int numStops;
    int dirty;
    int unk20[3];
    VGIColor16 *ramp;
} VGIGradient;

typedef struct VGIRampPaint {
    char unk00[64];
    VGIGradient s;
} VGIRampPaint;

typedef union VGIBits {
    float f;
    int i;
} VGIBits;

static __inline__ int vgiFloor(float x)
{
    VGIBits u;
    int r;

    u.f = x;
    r = vgiFtoi(u.i);
    return r;
}

static __inline__ unsigned short vgiUnitToFixed(float x)
{
    float v = x;

    v *= 16384.0f;
    if (v < 0.0f)
        return 0;
    if (v > 16384.0f)
        return 16384;
    return vgiFloor(v + 0.5f);
}

static __inline__ void vgiColorSetUnit(unsigned short *c, float r, float g, float b, float a)
{
    c[0] = vgiUnitToFixed(r);
    c[1] = vgiUnitToFixed(g);
    c[2] = vgiUnitToFixed(b);
    c[3] = vgiUnitToFixed(a);
}

static __inline__ void vgiColorFill(unsigned short *c, int r, int g, int b, int a)
{
    c[0] = r;
    c[1] = g;
    c[2] = b;
    c[3] = a;
}

static __inline__ float vgiRatio(int a, int b)
{
    return (float)a / (float)b;
}

static __inline__ float hgSub(float a, float b)
{
    return a - b;
}

static __inline__ float hgDiv(float a, float b)
{
    return a / b;
}

static __inline__ int hgLessEqual(float a, float b)
{
    return a <= b;
}

static __inline__ int hgLess(float a, float b)
{
    return a < b;
}

int vgiPaintRamp(VGIRampPaint *p)
{
    int size = sizeof(VGIRampStops);
    float *offsets;
    VGIColor16 *colors;
    float last;
    int n, valid, i, j, k;
    int count, src, dst;
    unsigned short half;

    if (p->s.dirty == 0)
        return 1;
    if (p->s.ramp == 0)
        p->s.ramp = vgiAllocTagged(VGI_QUEUE_TAG, size);
    if (p->s.ramp == 0)
        return 0;
    offsets = (float *)((char *)p->s.ramp + size - 34 * 4);
    colors = (VGIColor16 *)((char *)p->s.ramp + size - 34 * 4 - 34 * 8);
    n = 0;
    last = -3.40282347e+38f;
    valid = 1;
    for (j = 0; j < p->s.numStops; j++) {
        VGIColor16 c;
        float offset = p->s.stops[j].offset;

        vgiColorSetUnit(c.c, p->s.stops[j].r, p->s.stops[j].g, p->s.stops[j].b, p->s.stops[j].a);
        if (hgLess(offset, last))
            valid = 0;
        if (hgLessEqual(0.0f, offset) && hgLessEqual(offset, 1.0f)) {
            if (p->s.premultiplied)
                vgiColorPremultiply(c.c);
            if (n == 0 && offset > 0.0f) {
                offsets[n] = 0.0f;
                colors[n++] = c;
            }
            offsets[n] = offset;
            colors[n++] = c;
        }
        last = offset;
    }
    if (valid && n != 0) {
        if (offsets[n - 1] < 1.0f) {
            offsets[n] = 1.0f;
            colors[n] = colors[n - 1];
            n++;
        }
    }
    if (!valid || n == 0) {
        n = 0;
        offsets[n] = 0.0f;
        vgiColorFill(colors[n].c, 0, 0, 0, 16384);
        if (p->s.premultiplied)
            vgiColorPremultiply(colors[n].c);
        n++;
        offsets[n] = 1.0f;
        vgiColorFill(colors[n].c, 16384, 16384, 16384, 16384);
        if (p->s.premultiplied)
            vgiColorPremultiply(colors[n].c);
        n++;
    }
    j = 0;
    for (i = 0; i <= 255; i++) {
        float t = vgiRatio(i, 255);
        VGIColor16 c;

        vgiColorFill(c.c, 0, 0, 0, 0);
        while (j + 1 < n && hgLessEqual(offsets[j + 1], t))
            j++;
        if (j + 1 < n) {
            VGIColor16 a, b;
            float o0 = offsets[j];
            float o1 = offsets[j + 1];

            t = hgSub(t, o0);
            t = hgDiv(t, o1 - o0);
            a = colors[j];
            b = colors[j + 1];
            c = vgiColorLerp(a.c, b.c, vgiUnitToFixed(t));
        } else {
            c = colors[n - 1];
        }
        p->s.ramp[i] = c;
    }
    count = 256;
    src = 0;
    dst = count;
    half = vgiUnitToFixed(0.5f);
    while (count > 1) {
        count >>= 1;
        for (k = 0; k < count; k++)
            p->s.ramp[dst + k] = vgiColorLerp(p->s.ramp[src + k * 2].c, p->s.ramp[src + k * 2 + 1].c, half);
        src = dst;
        dst += count;
    }
    if (!p->s.premultiplied) {
        for (j = 510; j >= 0; j--)
            vgiColorPremultiply(p->s.ramp[j].c);
    }
    p->s.dirty = 0;
    return 1;
}
