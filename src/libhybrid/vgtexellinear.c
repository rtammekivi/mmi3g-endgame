#include "vgi.h"

typedef struct VGITexelFill {
    int unk00;
    int type;
    int tiling;
    int unk0c;
    VGIFormat format;
} VGITexelFill;

typedef struct VGITexelLevel {
    char *data;
    int stride;
    unsigned width;
    unsigned height;
} VGITexelLevel;

typedef struct VGITexelSource {
    char pad00[32];
    int xShift;
    int yShift;
    int border[4];
    VGITexelLevel *level;
} VGITexelSource;

extern VGIColor16 vgiPixelColor(char *base, const VGIFormat *f, int x, int y, int stride, int premul);

typedef union VGIWide {
    long long q;
    struct {
        unsigned lo;
        int hi;
    } w;
} VGIWide;

#define vgiMulsWide(p, a, b) __asm__("dmuls.l %2,%3\n\tsts macl,%1\n\tsts mach,%0" : "=r"((p).w.hi), "=r"((p).w.lo) : "r"(a), "r"(b))

static __inline__ int vgiIndexClamp(int v, int max)
{
    if (v > max)
        v = max;
    v &= ~(v >> 31);
    return v;
}

VGIColor16 vgiTexelLinear(const VGITexelFill *p, const VGITexelSource *t, const VGITexelLevel *l, int x, int y)
{
    VGIColor16 c0, c1, c2, c3;
    const VGIFormat *f = &p->format;
    char *data = l->data;
    int w = l->width;
    int h = l->height;
    int stride = l->stride;
    int premul = !(f->flags & 2);
    int x0, y0, x1, y1;
    unsigned fx, fy;

    if (p->tiling == 0x1d00) {
        VGIColor16 border;
        int ix, iy;
        VGIWide half, px, py;

        half.w.hi = 0;
        half.w.lo = 0x80000000u;
        vgiMulsWide(px, x, w << t->xShift);
        px.q -= half.q;
        vgiMulsWide(py, y, h << t->yShift);
        py.q -= half.q;
        ix = px.w.hi;
        iy = py.w.hi;
        border.c[0] = t->border[0];
        border.c[1] = t->border[1];
        border.c[2] = t->border[2];
        border.c[3] = t->border[3];
        fx = px.w.lo;
        fy = py.w.lo;
        if (ix < 0 || iy < 0 || ix >= w || iy >= h)
            c0 = border;
        else
            c0 = vgiPixelColor(data, f, ix, iy, stride, premul);
        if (ix + 1 < 0 || iy < 0 || ix + 1 >= w || iy >= h)
            c1 = border;
        else
            c1 = vgiPixelColor(data, f, ix + 1, iy, stride, premul);
        if (ix < 0 || iy + 1 < 0 || ix >= w || iy + 1 >= h)
            c2 = border;
        else
            c2 = vgiPixelColor(data, f, ix, iy + 1, stride, premul);
        if (ix + 1 < 0 || iy + 1 < 0 || ix + 1 >= w || iy + 1 >= h)
            c3 = border;
        else
            c3 = vgiPixelColor(data, f, ix + 1, iy + 1, stride, premul);
    } else {
        if (p->type == 4) {
            VGIWide half, px, py;

            half.w.hi = 0;
            half.w.lo = 0x80000000u;
            vgiMulsWide(px, x, w << 2);
            px.q -= half.q;
            vgiMulsWide(py, y, h << 2);
            py.q -= half.q;
            x0 = px.w.hi;
            y0 = py.w.hi;
            x1 = x0 + 1;
            y1 = y0 + 1;
            fx = px.w.lo;
            fy = py.w.lo;
            x0 = vgiIndexClamp(x0, w - 1);
            y0 = vgiIndexClamp(y0, h - 1);
            x1 = vgiIndexClamp(x1, w - 1);
            y1 = vgiIndexClamp(y1, h - 1);
        } else if (p->tiling == 0x1d01) {
            VGIWide half, px, py;

            half.w.hi = 0;
            half.w.lo = 0x80000000u;
            vgiMulsWide(px, x, w << t->xShift);
            px.q -= half.q;
            vgiMulsWide(py, y, h << t->yShift);
            py.q -= half.q;
            x0 = px.w.hi;
            y0 = py.w.hi;
            x1 = x0 + 1;
            y1 = y0 + 1;
            fx = px.w.lo;
            fy = py.w.lo;
            x0 = vgiIndexClamp(x0, w - 1);
            y0 = vgiIndexClamp(y0, h - 1);
            x1 = vgiIndexClamp(x1, w - 1);
            y1 = vgiIndexClamp(y1, h - 1);
        } else if (p->tiling == 0x1d02) {
            VGIWide half, px, py;

            half.w.hi = 0;
            half.w.lo = 0x80000000u;
            px.q = (unsigned long long)(unsigned)x * (unsigned)w - half.q;
            py.q = (unsigned long long)(unsigned)y * (unsigned)(h) - half.q;
            x0 = px.w.hi;
            y0 = py.w.hi;
            x1 = x0 + 1;
            y1 = y0 + 1;
            fx = px.w.lo;
            fy = py.w.lo;
            if (x0 < 0)
                x0 += w;
            if (y0 < 0)
                y0 += h;
            if (x1 == w)
                x1 = 0;
            if (y1 == h)
                y1 = 0;
        } else {
            VGIWide half, px, py;

            half.w.hi = 0;
            half.w.lo = 0x80000000u;
            px.q = (unsigned long long)(unsigned)x * (unsigned)(w * 2) - half.q;
            py.q = (unsigned long long)(unsigned)y * (unsigned)(h * 2) - half.q;
            x0 = px.w.hi;
            y0 = py.w.hi;
            x1 = x0 + 1;
            y1 = y0 + 1;
            fx = px.w.lo;
            fy = py.w.lo;
            if (x0 < 0)
                x0 += w * 2;
            if (y0 < 0)
                y0 += h * 2;
            if (x1 == w * 2)
                x1 = 0;
            if (y1 == h * 2)
                y1 = 0;
            if (x0 >= w)
                x0 = w * 2 - x0 - 1;
            if (y0 >= h)
                y0 = h * 2 - y0 - 1;
            if (x1 >= w)
                x1 = w * 2 - x1 - 1;
            if (y1 >= h)
                y1 = h * 2 - y1 - 1;
        }
        c0 = vgiPixelColor(data, f, x0, y0, stride, premul);
        c1 = vgiPixelColor(data, f, x1, y0, stride, premul);
        c2 = vgiPixelColor(data, f, x0, y1, stride, premul);
        c3 = vgiPixelColor(data, f, x1, y1, stride, premul);
    }
    c0 = vgiColorLerp((const unsigned short *)&c0, (const unsigned short *)&c1, fx >> 18);
    c2 = vgiColorLerp((const unsigned short *)&c2, (const unsigned short *)&c3, fx >> 18);
    return vgiColorLerp((const unsigned short *)&c0, (const unsigned short *)&c2, fy >> 18);
}
