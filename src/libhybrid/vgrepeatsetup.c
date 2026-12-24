#include "vgi.h"

typedef struct VGITexelSpan {
    int y;
    int count;
    int unk08[2];
    int x, dx;
    int py, dy;
    int expX, expY;
    int unk28[4];
    VGILevel *levels;
    int maxLevel;
} VGITexelSpan;

typedef struct VGITexelSpanOps {
    void *unk00[8];
    void (*fetch)(void *user, VGIState *paint, VGITexelSpan *s);
} VGITexelSpanOps;

typedef struct VGIRepeatMatrix {
    char pad000[0x27c];
    int expX;
    int expY;
    char pad284[0x2fc - 0x284];
    VGITexelSpanOps *ops;
} VGIRepeatMatrix;

typedef struct VGITexelPaint {
    int unk00;
    int tilingMode;
    int imageMode;
    int unk0c[3];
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

static __inline__ int vgiMinExp(int x, int m)
{
    int r = x;

    if (m < x)
        r = 31;
    return r;
}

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
    n += 2 >> x;
    return n;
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
    return n + vgiClz(x);
}

static __inline__ int vgiWideShift(int k, unsigned low, int high)
{
    unsigned r;
    int m;

    m = (k > 31) - 1;
    r = (low & ~m) | (high & m);
    low >>= 1;
    low &= m;
    r <<= k;
    k ^= 31;
    low >>= k;
    r |= low;
    return r;
}

static __inline__ int vgiWideShiftFirst(int k, unsigned low, int high)
{
    register unsigned r __asm__("r2");
    int m;

    m = (k > 31) - 1;
    r = (low & ~m) | (high & m);
    low >>= 1;
    low &= m;
    r <<= k;
    k ^= 31;
    low >>= k;
    r |= low;
    return r;
}

void vgiRepeatSpanSetup(VGIRepeatMatrix *st, void *user, VGITexelPaint *paint, VGITexelSpan *s, int y, int x, int count, int row, VGIImage *image, const int *m)
{
    int a, b, c, d, e, f;
    int sx, sy;
    int x0, dx, y0, dy;

    s->levels = image->levels;
    s->maxLevel = paint->filter == 4 ? image->numLevels - 1 : 0;
    a = m[0];
    b = m[1];
    c = m[2];
    d = m[3];
    e = m[4];
    f = m[5];
    s->y = y;
    s->count = count;
    sy = row * 2 + 1;
    sx = x * 2 + 1;
    if (paint->tilingMode == 4 || (unsigned)(paint->imageMode - 0x1d02) <= 1) {
        int u = a * sx + b * sy;
        int v = d * sx + e * sy;
        u += c;
        v += f;
        x0 = u;
        y0 = v;
        dx = a * 2;
        dy = d * 2;
    } else {
        VGIWide px = {vgiWideMul(a, sx) + vgiWideMul(b, sy) + vgiWideMul(c, 2)};
        VGIWide py = {vgiWideMul(d, sx) + vgiWideMul(e, sy) + vgiWideMul(f, 2)};
        int span = count * 2 - 2;
        long long pxEnd = px.q + vgiWideMul(a, span);
        VGIWide pyEnd = {py.q + vgiWideMul(d, span)};
        int nx = vgiWideClz(vgiWideAbs(px.q) | vgiWideAbs(pxEnd));
        __asm__("" : : "r"(nx), "r"(nx));
        int ny = vgiWideClz(vgiWideAbs(py.q) | vgiWideAbs(pyEnd.q));
        VGIWide wa = {a};
        VGIWide wd = {d};
        int ex = st->expX - nx + 34;
        int ey = st->expY - ny + 34;

        if (ex < 2) {
            nx += ex - 2;
            ex = 2;
        }
        if (ey < 2) {
            ny += ey - 2;
            ey = 2;
        }
        s->expX = vgiMinExp(ex, 31);
        s->expY = vgiMinExp(ey, 31);
        x0 = vgiWideShiftFirst(nx - 1, px.w.lo, px.w.hi);
        y0 = vgiWideShift(ny - 1, py.w.lo, py.w.hi);
        dx = vgiWideShift(nx, wa.w.lo, wa.w.hi);
        dy = vgiWideShift(ny, wd.w.lo, wd.w.hi);
    }
    {
        register int z __asm__("r4");
        __asm__ volatile ("" : "=r"(z));
    }
    s->x = x0;
    s->py = y0;
    s->dx = dx;
    {
        register int d0 __asm__("r0") = dy;
        s->dy = d0;
    }
    st->ops->fetch(user, (VGIState *)paint, s);
}
