#include "vgi.h"

int vgiFormatEqual(const VGIFormat *a, const VGIFormat *b)
{
    int eq = 0;
    if (a->rBits == b->rBits && a->rShift == b->rShift && a->gBits == b->gBits && a->gShift == b->gShift
        && a->bBits == b->bBits && a->bShift == b->bShift && a->aBits == b->aBits && a->aShift == b->aShift
        && a->lBits == b->lBits && a->lShift == b->lShift && a->order == b->order
        && a->flags == b->flags)
        eq = 1;
    return eq;
}

static __inline__ int vgiMin(int a, int b)
{
    if (b > a)
        b = a;
    return b;
}

static __inline__ unsigned short vgiUnitDiv(unsigned short n, unsigned short d)
{
    unsigned short x = ((unsigned)n << 14) / d;
    if (x > 16384)
        x = 16384;
    return x;
}

void vgiColorUnpremultiply(unsigned short *c)
{
    unsigned short a = c[3];
    if (a == 0) {
        c[0] = c[1] = c[2] = 0;
        return;
    }
    c[0] = vgiUnitDiv(c[0], c[3]);
    c[1] = vgiUnitDiv(c[1], c[3]);
    c[2] = vgiUnitDiv(c[2], c[3]);
}

VGIColor16 vgiColorLerp(const unsigned short *a, const unsigned short *b, unsigned short t)
{
    VGIColor16 r;
    unsigned s = 16384 - t;
    r.c[0] = (a[0] * s + b[0] * t + 8192) >> 14;
    r.c[1] = (a[1] * s + b[1] * t + 8192) >> 14;
    r.c[2] = (a[2] * s + b[2] * t + 8192) >> 14;
    r.c[3] = (a[3] * s + b[3] * t + 8192) >> 14;
    return r;
}

void vgiColorPremultiply(unsigned short *c)
{
    unsigned a;
    c[0] = (c[0] * (a = c[3]) + 8192u) >> 14;
    c[1] = (c[1] * a + 8192u) >> 14;
    c[2] = (c[2] * a + 8192u) >> 14;
}

void vgiColorConvert(unsigned short *c, int flags)
{
    if (flags == 0)
        return;
    if ((flags & 1) && c[3] != 16384)
        vgiColorUnpremultiply(c);
    if (flags & 4) {
        c[0] = vgiLinearToGamma(c[0]);
        c[1] = vgiLinearToGamma(c[1]);
        c[2] = vgiLinearToGamma(c[2]);
    } else if (flags & 2) {
        c[0] = vgiGammaToLinear(c[0]);
        c[1] = vgiGammaToLinear(c[1]);
        c[2] = vgiGammaToLinear(c[2]);
    }
    if ((flags & 8) && c[3] != 16384)
        vgiColorPremultiply(c);
}

#define VGI_EXPAND(v, bits, shift) ({ \
    unsigned x_ = ((v) >> (shift)) & ((1 << (bits)) - 1); \
    int n_; \
    for (n_ = (bits); n_ <= 14; n_ += n_) \
        x_ |= x_ << n_; \
    x_ = ((x_ >> (n_ - 15)) + 1) >> 1; \
    x_; \
})

static __inline__ unsigned short vgiExpand(unsigned v, int bits, int shift)
{
    int n;
    v = (v >> shift) & ((1 << bits) - 1);
    for (n = bits; n <= 14; n += n)
        v |= v << n;
    v = ((v >> (n - 15)) + 1) >> 1;
    return v;
}

void vgiColorSet(unsigned short *c, unsigned v, const VGIFormat *f)
{
    if (f->lBits) {
        c[0] = c[1] = c[2] = vgiExpand(v, f->lBits, f->lShift);
        c[3] = 16384;
        return;
    }
    if (f->rgb) {
        c[0] = VGI_EXPAND(v, f->rBits, f->rShift);
        c[1] = VGI_EXPAND(v, f->gBits, f->gShift);
        c[2] = VGI_EXPAND(v, f->bBits, f->bShift);
    } else {
        c[0] = c[1] = c[2] = 16384;
    }
    if (f->aBits) {
        c[3] = VGI_EXPAND(v, f->aBits, f->aShift);
        if (f->flags & 2) {
            c[0] = vgiMin(c[0], c[3]);
            c[1] = vgiMin(c[1], c[3]);
            c[2] = vgiMin(c[2], c[3]);
        }
    } else {
        c[3] = 16384;
    }
}
