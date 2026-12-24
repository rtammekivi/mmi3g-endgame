#include <string.h>
#include "vgi.h"

typedef struct VGITexelLevel {
    char *data;
    int stride;
    unsigned width;
    unsigned height;
} VGITexelLevel;

typedef struct VGITexelFill {
    int unk00;
    int type;
    int tiling;
    int unk0c;
    VGIFormat format;
    int filter;
    int affine;
} VGITexelFill;

typedef struct VGITexelSource {
    VGIColor16 *out;
    int count;
    int level;
    unsigned short fraction;
    unsigned short unk0e;
    int x;
    int dx;
    int y;
    int dy;
    int w;
    int dw;
    int unk28[4];
    const VGITexelLevel *levels;
    int maxLevel;
    int m[8];
    int exponent;
} VGITexelSource;

typedef union VGIWide {
    long long q;
    struct {
        unsigned lo;
        int hi;
    } w;
} VGIWide;

extern const unsigned char vgiReciprocals[256] __asm__("d_0004a684") __attribute__((visibility("hidden")));
extern VGIColor16 vgiTexelPoint(const VGITexelFill *p, const VGITexelSource *t, int x, int y);
extern VGIColor16 vgiTexelLinear(const VGITexelFill *p, const VGITexelSource *t, const VGITexelLevel *l, int x, int y);

#define vgiMulsWide(p, a, b) __asm__("dmuls.l %2,%3\n\tsts macl,%1\n\tsts mach,%0\n" : "=r"((p).w.hi), "=r"((p).w.lo) : "r"(a), "r"(b))

static __inline__ int vgiMulsHigh(int a, int b)
{
    int hi;

    __asm__("dmuls.l %1,%2\n\tsts mach,%0\n" : "=r"(hi) : "r"(a), "r"(b));
    return hi;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b > a)
        a = b;
    return a;
}

static __inline__ unsigned vgiMaxu(unsigned a, unsigned b)
{
    if (b > a)
        a = b;
    return a;
}

static __inline__ int vgiMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

static __inline__ int vgiLeadingZeros(unsigned x)
{
    int n = 0;

    if (x <= 0xffff)
        n += 16;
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

#define vgiMulHighTo(r, x, n) __asm__("dmulu.l %1,%2\n\tsts mach,%0\n" : "=r"(r) : "r"(x), "r"(n))

#define vgiReciprocalTo(d, v) { \
    unsigned x = v; \
    unsigned q0 = vgiReciprocals[x >> 23 & 0xff] << 24; \
    unsigned t; \
 \
    vgiMulHighTo(t, q0, x); \
    t = ~t; \
    vgiMulHighTo(t, q0, t); \
    q0 = t; \
    q0 += q0; \
    vgiMulHighTo(x, q0, x); \
    x = ~x; \
    vgiMulHighTo(d, q0, x); \
}

static __inline__ int vgiWideShift(long long v, int s)
{
    VGIWide u;
    int hi;
    unsigned lo;
    unsigned l;

    u.q = v;
    hi = u.w.hi;
    lo = u.w.lo;
    l = s ? lo : 0;
    return hi << s | l >> (32 - s);
}

static __inline__ int vgiMulShift(int a, int b, int s)
{
    VGIWide p;

    vgiMulsWide(p, a, b);
    return vgiWideShift(p.q, s);
}

static __inline__ int vgiAbs(int x)
{
    int s = x >> 31;

    return (s ^ x) - s;
}

static __inline__ int vgiWideLeadingZeros(long long v)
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
    return n + vgiLeadingZeros(x);
}

static __inline__ unsigned vgiWideShiftHigh(int k, unsigned high, unsigned low)
{
    int m = (k > 31) - 1;

    high = (low & ~m) | (high & m);
    low >>= 1;
    low &= m;
    high <<= k;
    k ^= 31;
    low >>= k;
    high |= low;
    return high;
}

static __inline__ VGIColor16 vgiTexelTrilinear(const VGITexelFill *p, const VGITexelSource *t, const VGITexelLevel *l0, const VGITexelLevel *l1, int x, int y, unsigned short f)
{
    VGIColor16 a, b;

    a = vgiTexelLinear(p, t, l0, x, y);
    b = vgiTexelLinear(p, t, l1, x, y);
    return vgiColorLerp((const unsigned short *)&a, (const unsigned short *)&b, f);
}

__attribute__((visibility("hidden"))) void vgiTexelSpan(void *unused, const VGITexelFill *p, const VGITexelSource *t)
{
    int x = t->x;
    int dx = t->dx;
    int y = t->y;
    int dy = t->dy;
    int i;
    int count = t->count;
    int filter = p->filter;
    VGIColor16 *out = t->out;

    if (p->affine) {
        if (filter == 1) {
            for (i = 0; i < count; i++) {
                out[i] = vgiTexelPoint(p, t, x, y);
                x += dx;
                y += dy;
            }
        } else if (filter == 2) {
            for (i = 0; i < count; i++) {
                out[i] = vgiTexelLinear(p, t, &t->levels[t->level], x, y);
                x += dx;
                y += dy;
            }
        } else {
            const VGITexelLevel *l0 = &t->levels[t->level];
            const VGITexelLevel *l1 = &t->levels[vgiMin(t->level + 1, t->maxLevel)];
            unsigned short f = t->fraction >> 2;

            for (i = 0; i < count; i++) {
                out[i] = vgiTexelTrilinear(p, t, l0, l1, x, y, f);
                x += dx;
                y += dy;
            }
        }
    } else {
        int w = t->w;
        int dw = t->dw;

        if (filter == 1) {
            for (i = 0; i < count; i++) {
                int d = vgiMax(w, 1);
                int n = vgiLeadingZeros(d);
                unsigned q;
                int u, v;

                vgiReciprocalTo(q, d << n);
                u = vgiMulShift(x, q, n);
                v = vgiMulShift(y, q, n);
                out[i] = vgiTexelPoint(p, t, u, v);
                x += dx;
                y += dy;
                w += dw;
            }
        } else if (filter == 2) {
            for (i = 0; i < count; i++) {
                int d = vgiMax(w, 1);
                int n = vgiLeadingZeros(d);
                unsigned q;
                int u, v;

                vgiReciprocalTo(q, d << n);
                u = vgiMulShift(x, q, n);
                v = vgiMulShift(y, q, n);
                out[i] = vgiTexelLinear(p, t, &t->levels[t->level], u, v);
                x += dx;
                y += dy;
                w += dw;
            }
        } else {
            const VGITexelLevel *levels = t->levels;
            int exponent = t->exponent;
            int m0 = t->m[0];
            int m2 = t->m[2];
            int m1 = t->m[1];
            int m3 = t->m[3];
            int m4 = t->m[4];
            int m6 = t->m[6];
            int m5 = t->m[5];
            int m7 = t->m[7];
            int maxLevel = t->maxLevel;
            VGIWide lod;
            unsigned short f;

            for (i = 0; i < count; i++) {
                int d = vgiMax(w, 1);
                int n = vgiLeadingZeros(d);
                int level, h;
                unsigned q;
                int u, v;
                unsigned d0, d1, d2, d3, e;

                vgiReciprocalTo(q, d << n);
                u = vgiMulShift(x, q, n);
                v = vgiMulShift(y, q, n);
                d0 = vgiAbs(vgiMulsHigh(u, m4) - m0);
                d1 = vgiAbs(vgiMulsHigh(v, m6) - m1);
                d2 = vgiAbs(vgiMulsHigh(u, m5) - m2);
                d3 = vgiAbs(vgiMulsHigh(v, m7) - m3);
                e = vgiMaxu(vgiMaxu(vgiMaxu(d0, d1), d2), d3);
                lod.q = (unsigned long long)e * q;
                level = vgiWideLeadingZeros(lod.q);
                h = vgiWideShiftHigh(level & 63, lod.w.hi, lod.w.lo);
                level = exponent + n - level;
                if (level < 0) {
                    out[i] = vgiTexelLinear(p, t, &t->levels[t->level], u, v);
                } else {
                    const VGITexelLevel *l0, *l1;

                    f = h >> 17 & 0x3fff;
                    level = vgiMin(level, maxLevel);
                    l0 = &levels[level];
                    l1 = &levels[vgiMin(level + 1, maxLevel)];
                    out[i] = vgiTexelTrilinear(p, t, l0, l1, u, v, f);
                }
                x += dx;
                y += dy;
                w += dw;
            }
        }
    }
}
