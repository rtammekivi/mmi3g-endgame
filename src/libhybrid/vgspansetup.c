#include "vgi.h"

typedef struct VGITexelSpan {
    int y;
    int count;
    int unk08[2];
    int x, dx;
    int py, dy;
    int w, dw;
    int unk28[4];
    VGILevel *levels;
    int maxLevel;
    int unk40[8];
    int exponent;
} VGITexelSpan;

typedef struct VGITexelSpanOps {
    void *unk00[8];
    void (*fetch)(void *user, VGIState *paint, VGITexelSpan *s);
} VGITexelSpanOps;

typedef struct VGITexelMatrix {
    char pad000[0x284];
    int m[9];
    int exponent;
    char pad2ac[0x2fc - 0x2ac];
    VGITexelSpanOps *ops;
} VGITexelMatrix;

typedef struct VGITexelPaint {
    int unk00[6];
    int filter;
} VGITexelPaint;

typedef union VGIWide {
    long long q;
    struct {
        unsigned lo;
        int hi;
    } w;
} VGIWide;

#define vgiMulsWide(p, a, b) __asm__("dmuls.l %2,%3\n\tsts macl,%1\n\tsts mach,%0\n" : "=r"((p).w.hi), "=r"((p).w.lo) : "r"(a), "r"(b))

static __inline__ long long vgiWideMul(int a, int b)
{
    VGIWide p;

    vgiMulsWide(p, a, b);
    return p.q;
}

static __inline__ long long vgiWideAbs(long long v)
{
    long long r;

    if (v < 0)
        r = -v;
    else
        r = v;
    return r;
}

static __inline__ int vgiClz(unsigned x)
{
    int n = 0;

    if (x <= 0xffff)
        n = 16;
    else
        x >>= 16;
    if (x <= 0xff)
        n += 8;
    else
        x >>= 8;
    if (x <= 15)
        n += 4;
    else
        x >>= 4;
    if (x <= 3)
        n += 2;
    else
        x >>= 2;
    return n + (2 >> x);
}

static __inline__ int vgiWideClz(long long v)
{
    VGIWide u;
    unsigned x;
    int n;

    u.q = v;
    x = u.w.hi;
    n = 0;
    if (x == 0) {
        x = u.w.lo;
        n = 32;
    }
    return vgiClz(x) + n;
}

#define vgiWideShiftTo(d, v, n) { \
    unsigned low, r; \
    int m; \
    int k = n; \
 \
    low = v.w.lo; \
    m = (k > 31) - 1; \
    r = (low & ~m) | (v.w.hi & m); \
    low >>= 1; \
    low &= m; \
    r <<= k; \
    k ^= 31; \
    low >>= k; \
    d = r | low; \
}

static __inline__ int vgiWideShift(long long v, int s)
{
    VGIWide u;
    int d;

    u.q = v;
    vgiWideShiftTo(d, u, s);
    return d;
}

void vgiTexelSpanSetup(VGITexelMatrix *st, void *user, VGITexelPaint *paint, VGITexelSpan *s, int y, int x, int count, int row, VGIImage *image)
{
    int a, b, c, d, e, f, g, h, i;

    s->levels = image->levels;
    s->maxLevel = paint->filter == 4 ? image->numLevels - 1 : 0;
    s->y = y;
    s->count = count;
    a = st->m[0];
    b = st->m[1];
    c = st->m[2];
    d = st->m[3];
    e = st->m[4];
    f = st->m[5];
    g = st->m[6];
    h = st->m[7];
    i = st->m[8];
    {
        int sx = x * 2 + 1;
        int sy = row * 2 + 1;
        VGIWide px = {vgiWideMul(a, sx) + vgiWideMul(b, sy) + vgiWideMul(c, 2)};
        VGIWide py = {vgiWideMul(d, sx) + vgiWideMul(e, sy) + vgiWideMul(f, 2)};
        VGIWide pz = {vgiWideMul(g, sx) + vgiWideMul(h, sy) + vgiWideMul(i, 2)};
        long long end = pz.q + vgiWideMul(count * 2 - 2, g);
        int n = vgiWideClz(vgiWideAbs(pz.q) | vgiWideAbs(end));

        vgiWideShiftTo(s->x, px, n - 2);
        vgiWideShiftTo(s->py, py, n - 2);
        vgiWideShiftTo(s->w, pz, n - 2);
        s->dx = vgiWideShift(a, n - 1);
        s->dy = vgiWideShift(d, n - 1);
        s->dw = vgiWideShift(g, n - 1);
        s->exponent = n + st->exponent - 19;
        st->ops->fetch(user, (VGIState *)paint, s);
    }
}
