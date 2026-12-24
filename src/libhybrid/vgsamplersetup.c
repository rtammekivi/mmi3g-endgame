#include "vgi.h"

typedef struct VGIMatrix9 {
    float a, b, c, d, e, f, g, h, i;
} VGIMatrix9;

typedef union VGIFloatBits {
    float f;
    int i;
} VGIFloatBits;

typedef union VGIWide {
    long long q;
    struct {
        unsigned lo;
        int hi;
    } w;
} VGIWide;

typedef struct VGISamplerImage {
    int unk00[3];
    VGIFormat format;
    int unk14;
    int width;
    int height;
    int unk20[3];
    int numLevels;
} VGISamplerImage;

typedef struct VGISamplerPaint {
    int unk00[16];
    struct {
        int unk00[9];
        int tiling;
    } s;
} VGISamplerPaint;

typedef struct VGISampler {
    void *ops;
    int kind;
    int tiling;
    int layout;
    int format[2];
    int filter;
    int affine;
    int unk20[2];
} VGISampler;

typedef struct VGISamplerSpan {
    int unk00[2];
    int level;
    int fraction;
    int unk10[6];
    int color[4];
    int unk38;
    int maxLevel;
    struct {
        int m[8];
        int unk20;
        const void *table;
    } s;
} VGISamplerSpan;

typedef struct VGIAffineMap {
    int m[6];
    int xExponent;
    int yExponent;
} VGIAffineMap;

typedef struct VGISamplerState {
    int unk000[135];
    VGIMatrix9 paintMatrix;
    VGIMatrix9 imageMatrix;
    VGIAffineMap paintMap;
    int m[9];
    int exponent;
    unsigned short tileFill[4];
    int unk2b4[2];
    struct {
        int unk00[5];
        VGISamplerPaint *paint;
        int imageFilter;
        int paintFilter;
    } t;
    int unk2dc[8];
    void *ops;
} VGISamplerState;

extern const char vgiSamplerTable[] __asm__("d_0004994c") __attribute__((visibility("hidden")));
extern int hgBitsToFixed(int x, int shift);
extern int hgFloor(int x);
extern double hgFabs(double x) __asm__("fabs");

#define vgiMulsWide(p, a, b) __asm__("dmuls.l %2,%3\n\tsts macl,%1\n\tsts mach,%0\n" : "=r"((p).w.hi), "=r"((p).w.lo) : "r"(a), "r"(b))

static __inline__ int vgiWideShift(long long v, int s)
{
    VGIWide u;
    unsigned hi, lo;

    u.q = v;
    hi = u.w.hi;
    lo = u.w.lo;
    if (s > 31) {
        hi = lo;
    } else {
        hi <<= s;
        lo >>= 32 - s;
        hi |= lo;
    }
    return hi;
}

static __inline__ int vgiMulFixed(int a, int b)
{
    VGIWide p;

    vgiMulsWide(p, a, b);
    return vgiWideShift(p.q, 21);
}

static __inline__ int vgiBits(float f)
{
    VGIFloatBits u;

    u.f = f;
    return u.i;
}

static __inline__ int vgiToFixed(float f, int shift)
{
    int r;

    r = hgBitsToFixed(vgiBits(f), shift);
    return r;
}

static __inline__ float vgiFloorf(float f)
{
    VGIFloatBits u;

    u.f = f;
    u.i = hgFloor(u.i);
    return u.f;
}

static __inline__ float hgAbs(float a)
{
    return hgFabs(a);
}

static __inline__ float hgMax(float a, float b)
{
    return a > b ? a : b;
}

static __inline__ float hgMul(float a, float b)
{
    return a * b;
}

static __inline__ int hgNotEqual(float a, float b)
{
    return a != b;
}

static __inline__ float hgReciprocal(float a)
{
    return hgNotEqual(a, 0.0f) ? 1.0f / a : 0.0f;
}

static __inline__ int vgiPositive(int x)
{
    int s = x > 0;

    x &= -s;
    return x;
}

static __inline__ int vgiLevel(float v)
{
    return v > 0.0f ? vgiPositive(vgiBits(v) - 0x3f800000) : 0;
}

static __inline__ unsigned vgiMaxExponent(unsigned a, float f)
{
    unsigned b = vgiBits(f) * 2;

    if (b > a)
        a = b;
    return a;
}

static __inline__ int vgiExponentShift(unsigned a)
{
    return 127 - (a >> 24);
}

static __inline__ int vgiIsZero(int v)
{
    return v == 0;
}

static __inline__ int vgiIsAffine(const VGISamplerState *st, int second)
{
    return second == 0 || (st->imageMatrix.g == 0.0f && st->imageMatrix.h == 0.0f);
}

static __inline__ int vgiIsInteger(float f)
{
    return f == vgiFloorf(f);
}

void vgiSamplerSetup(VGISamplerState *st, VGISampler *s, VGISamplerSpan *span, VGISamplerImage *image, int second)
{
    int affine;
    VGIMatrix9 *m = second ? &st->imageMatrix : &st->paintMatrix;
    int base = 0;
    int width = image->width;
    int height = image->height;
    float iw = 1.0f / width;
    float ih = 1.0f / height;

    s->ops = st->ops;
    s->kind = second ? 4 : 5;
    s->tiling = second ? 0x1d01 : st->t.paint->s.tiling;
    s->layout = image->format.unk0_24;
    s->format[0] = ((int *)&image->format)[0] & 0xffffff;
    s->format[1] = ((int *)&image->format)[1] & 0xc1ffffff;
    span->s.table = vgiSamplerTable;
    affine = vgiIsAffine(st, second);
    s->affine = affine;
    if (second && affine && st->imageMatrix.a == 1.0f && st->imageMatrix.e == 1.0f && st->imageMatrix.i == 1.0f
        && st->imageMatrix.b == 0.0f && st->imageMatrix.d == 0.0f && vgiIsInteger(st->imageMatrix.c) && vgiIsInteger(st->imageMatrix.f)) {
        s->filter = 1;
    } else {
        s->filter = second ? st->t.imageFilter : st->t.paintFilter;
        if (second && affine && hgNotEqual(m->i, 1.0f)) {
            float k = hgReciprocal(m->i);

            m->a *= k;
            m->b *= k;
            m->c *= k;
            m->d *= k;
            m->e *= k;
            m->f *= k;
            m->i = 1.0f;
        }
    }
    if (s->filter == 4) {
        if (affine) {
            float a = m->a;
            float d = m->d;
            float b = m->b;
            float e = m->e;
            float v;
            int x, level;

            v = hgMax(hgMax(hgMax(hgAbs(a), hgAbs(d)), hgAbs(b)), hgAbs(e));
            x = vgiLevel(v);
            level = x >> 23;
            if (level >= image->numLevels - 1) {
                span->level = image->numLevels - 1;
                span->fraction = 0;
            } else {
                span->level = level;
                span->fraction = (unsigned)(x << 9) >> 16;
            }
        } else {
            float a = st->imageMatrix.a;
            float b = st->imageMatrix.b;
            float c = st->imageMatrix.c;
            float d = st->imageMatrix.d;
            float e = st->imageMatrix.e;
            float f = st->imageMatrix.f;
            float g = st->imageMatrix.g;
            float h = st->imageMatrix.h;
            float i = st->imageMatrix.i;
            unsigned x = vgiBits(a) * 2;
            int w, t, gx, hx;

            x = vgiMaxExponent(x, b);
            x = vgiMaxExponent(x, c);
            x = vgiMaxExponent(x, d);
            x = vgiMaxExponent(x, e);
            x = vgiMaxExponent(x, f);
            x = vgiMaxExponent(x, g);
            x = vgiMaxExponent(x, h);
            x = vgiMaxExponent(x, i);
            base = vgiExponentShift(x);
            w = image->width;
            t = image->height;
            gx = vgiToFixed(g, base + 30);
            hx = vgiToFixed(h, base + 30);
            span->s.m[0] = vgiToFixed(a, base + 17);
            span->s.m[1] = vgiToFixed(d, base + 17);
            span->s.m[2] = vgiToFixed(b, base + 17);
            span->s.m[3] = vgiToFixed(e, base + 17);
            span->s.m[4] = vgiMulFixed(gx, w);
            span->s.m[5] = vgiMulFixed(hx, w);
            span->s.m[6] = vgiMulFixed(gx, t);
            span->s.m[7] = vgiMulFixed(hx, t);
        }
        span->maxLevel = image->numLevels - 1;
    } else {
        span->level = 0;
        span->fraction = 0;
    }
    if (affine) {
        VGIAffineMap *out = second ? (VGIAffineMap *)st->m : &st->paintMap;
        float a = hgMul(m->a, iw);
        float b = hgMul(m->b, iw);
        float c = hgMul(m->c, iw);
        float d = hgMul(m->d, ih);
        float e = hgMul(m->e, ih);
        float f = hgMul(m->f, ih);
        unsigned x = 0x7f000000;
        unsigned y = 0x7f000000;
        int ex, ey;
        int m0, m1, m2, m3, m4, m5;

        x = vgiMaxExponent(x, a);
        x = vgiMaxExponent(x, b);
        x = vgiMaxExponent(x, c);
        y = vgiMaxExponent(y, d);
        y = vgiMaxExponent(y, e);
        y = vgiMaxExponent(y, f);
        ex = 127 - (x >> 24);
        ey = 127 - (y >> 24);
        if (second) {
            int kx = ex + 30;
            int ky = ey + 30;

            ex = -ex;
            ey = -ey;
            if (ex <= 31) {
                m0 = vgiToFixed(a, kx - 1) << ex;
                m1 = vgiToFixed(b, kx - 1) << ex;
                m2 = vgiToFixed(c, kx) << ex;
            } else {
                m0 = 0;
                m1 = 0;
                m2 = 0;
            }
            if (ey <= 31) {
                m3 = vgiToFixed(d, ky - 1) << ey;
                m4 = vgiToFixed(e, ky - 1) << ey;
                m5 = vgiToFixed(f, ky) << ey;
            } else {
                m3 = 0;
                m4 = 0;
                m5 = 0;
            }
        } else {
            int kx = ex + 30;
            int ky = ey + 30;

            ex = -ex;
            ey = -ey;
            st->paintMap.xExponent = ex;
            st->paintMap.yExponent = ey;
            m0 = vgiToFixed(a, kx);
            m1 = vgiToFixed(b, kx);
            m2 = vgiToFixed(c, kx);
            m3 = vgiToFixed(d, ky);
            m4 = vgiToFixed(e, ky);
            m5 = vgiToFixed(f, ky);
            switch (s->tiling) {
            case 0x1d00:
            case 0x1d01:
                break;
            case 0x1d02:
                ex++;
                ey++;
            case 0x1d03:
                if (ex <= 31) {
                    m0 <<= ex;
                    m1 <<= ex;
                    m2 <<= ex;
                } else {
                    m0 = 0;
                    m1 = 0;
                    m2 = 0;
                }
                if (ey <= 31) {
                    m3 <<= ey;
                    m4 <<= ey;
                    m5 <<= ey;
                } else {
                    m3 = 0;
                    m4 = 0;
                    m5 = 0;
                }
                m2 *= 2;
                m5 *= 2;
                break;
            }
        }
        out->m[0] = m0;
        out->m[1] = m1;
        out->m[2] = m2;
        out->m[3] = m3;
        out->m[4] = m4;
        out->m[5] = m5;
    } else {
        float a = hgMul(st->imageMatrix.a, iw);
        float b = hgMul(st->imageMatrix.b, iw);
        float c = hgMul(st->imageMatrix.c, iw);
        float d = hgMul(st->imageMatrix.d, ih);
        float e = hgMul(st->imageMatrix.e, ih);
        float f = hgMul(st->imageMatrix.f, ih);
        float g = st->imageMatrix.g;
        float h = st->imageMatrix.h;
        float i = st->imageMatrix.i;
        unsigned x = vgiBits(a) * 2;
        int k;

        x = vgiMaxExponent(x, b);
        x = vgiMaxExponent(x, c);
        x = vgiMaxExponent(x, d);
        x = vgiMaxExponent(x, e);
        x = vgiMaxExponent(x, f);
        x = vgiMaxExponent(x, g);
        x = vgiMaxExponent(x, h);
        x = vgiMaxExponent(x, i);
        k = vgiExponentShift(x);
        st->exponent = k - base;
        k += 30;
        st->m[0] = vgiToFixed(a, k);
        st->m[1] = vgiToFixed(b, k);
        st->m[2] = vgiToFixed(c, k);
        st->m[3] = vgiToFixed(d, k);
        st->m[4] = vgiToFixed(e, k);
        st->m[5] = vgiToFixed(f, k);
        st->m[6] = vgiToFixed(g, k);
        st->m[7] = vgiToFixed(h, k);
        st->m[8] = vgiToFixed(i, k);
    }
    if (second == 0 && st->t.paint->s.tiling == 0x1d00) {
        span->color[0] = st->tileFill[0];
        span->color[1] = st->tileFill[1];
        span->color[2] = st->tileFill[2];
        span->color[3] = st->tileFill[3];
    }
    s->unk20[0] = 0;
    s->unk20[1] = 0;
}
