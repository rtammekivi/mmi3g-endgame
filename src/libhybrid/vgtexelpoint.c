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

#define vgiFixedClamp(s, x, shift) \
    if ((x) > (int)((s) >> (shift))) \
        (s) = -1; \
    else \
        (s) &= -((x) >= 0)

#define vgiFixedScale(x, n) ({ \
    unsigned hi; \
    __asm__("dmulu.l %1,%2\n\tsts mach,%0" : "=r"(hi) : "r"(x), "r"(n) : "mach", "macl"); \
    hi; })

VGIColor16 vgiTexelPoint(const VGITexelFill *p, const VGITexelSource *t, int x, int y)
{
    const VGIFormat *f = &p->format;
    const VGITexelLevel *l = t->level;
    char *data = l->data;
    int stride = l->stride;
    unsigned w = l->width;
    unsigned h = l->height;
    VGIColor16 c;
    VGIColor16 border;

    border.c[0] = t->border[0];
    border.c[1] = t->border[1];
    border.c[2] = t->border[2];
    border.c[3] = t->border[3];
    if (p->type == 4) {
        unsigned u = x << 2;
        unsigned v = y << 2;

        vgiFixedClamp(u, x, 2);
        vgiFixedClamp(v, y, 2);
        x = vgiFixedScale(u, w);
        y = vgiFixedScale(v, h);
    } else if (p->tiling == 0x1d00) {
        unsigned u = x << t->xShift;
        unsigned v = y << t->yShift;

        if (x > (int)(u >> t->xShift))
            return border;
        if (x < 0)
            return border;
        if (y > (int)(v >> t->yShift))
            return border;
        if (y < 0)
            return border;
        x = vgiFixedScale(u, w);
        y = vgiFixedScale(v, h);
    } else if (p->tiling == 0x1d01) {
        unsigned u = x << t->xShift;
        unsigned v = y << t->yShift;

        vgiFixedClamp(u, x, t->xShift);
        vgiFixedClamp(v, y, t->yShift);
        x = vgiFixedScale(u, w);
        y = vgiFixedScale(v, h);
    } else {
        if (p->tiling != 0x1d02) {
            x ^= x >> 31;
            x += x;
            y ^= y >> 31;
            y += y;
        }
        x = vgiFixedScale(x, w);
        y = vgiFixedScale(y, h);
    }
    c = vgiPixelColor(data, f, x, y, stride, !(f->flags & 2));
    return c;
}
