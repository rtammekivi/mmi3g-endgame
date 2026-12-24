#define vgiMulsHigh(hi, a, b) __asm__("dmuls.l %1,%2\n\tsts mach,%0" : "=r"(hi) : "r"(a), "r"(b))

typedef union VGIWide {
    unsigned long long q;
    struct {
        unsigned lo;
        unsigned hi;
    } w;
} VGIWide;

static __inline__ unsigned long long vgiWideJoin(unsigned hi, unsigned lo) __attribute__((always_inline));

static __inline__ unsigned long long vgiWideJoin(unsigned hi, unsigned lo)
{
    VGIWide u;

    u.w.hi = hi;
    u.w.lo = lo;
    return u.q;
}

static __inline__ unsigned long long vgiWideMake(unsigned lo, unsigned hi) __attribute__((always_inline));

static __inline__ unsigned long long vgiWideMake(unsigned lo, unsigned hi)
{
    VGIWide u;

    u.w.lo = lo;
    u.w.hi = hi;
    return u.q;
}

static __inline__ int vgiMin(int a, int b) __attribute__((always_inline));

static __inline__ int vgiMin(int a, int b)
{
    if (a < b)
        b = a;
    return b;
}

static __inline__ int vgiClz(unsigned x) __attribute__((always_inline));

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

static __inline__ int vgiWideClz(unsigned long long v) __attribute__((always_inline));

static __inline__ int vgiWideClz(unsigned long long v)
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

static __inline__ unsigned long long vgiWideShiftUp(unsigned long long v, int k) __attribute__((always_inline));

static __inline__ unsigned long long vgiWideShiftUp(unsigned long long v, int k)
{
    VGIWide u;
    unsigned hi;
    unsigned lo;

    u.q = v;
    hi = u.w.hi;
    lo = u.w.lo;
    if (k & 32) {
        hi = lo;
        lo = 0;
        k &= 31;
    }
    if (k) {
        hi <<= k;
        hi += lo >> (32 - k);
        lo <<= k;
    }
    return vgiWideJoin(hi, lo);
}

static __inline__ unsigned vgiDivideSteps(unsigned *carry, unsigned long long *rest, unsigned d, int n) __attribute__((always_inline));

static __inline__ unsigned vgiDivideSteps(unsigned *carry, unsigned long long *rest, unsigned d, int n)
{
    VGIWide u;
    unsigned lo;
    unsigned hi;
    unsigned c;
    unsigned q;

    u.q = *rest;
    hi = u.w.hi;
    lo = u.w.lo;
    c = *carry;
    q = 0;
    do {
        if (!c)
            c = hi >= d;
        if (c)
            hi -= d;
        q = q * 2 + c;
        c = hi >> 31;
        {
            VGIWide t;

            t.q = vgiWideJoin(hi, lo) + vgiWideJoin(hi, lo);
            lo = t.w.lo;
            hi = t.w.hi;
        }
    } while (--n != -1);
    *rest = vgiWideMake(lo, hi);
    *carry = c;
    return q;
}

static __inline__ unsigned long long vgiWideDivide(unsigned long long v, unsigned d) __attribute__((always_inline));

static __inline__ unsigned long long vgiWideDivide(unsigned long long v, unsigned d)
{
    unsigned carry;
    unsigned hi;
    unsigned lo;
    int kv;
    int kd;

    if (d > v)
        return vgiWideMake(0, 0);
    kd = vgiClz(d);
    d <<= kd;
    kv = vgiWideClz(v);
    v = vgiWideShiftUp(v, kv);
    carry = 0;
    hi = 0;
    if (kd - kv >= 0)
        hi = vgiDivideSteps(&carry, &v, d, kd - kv);
    lo = vgiDivideSteps(&carry, &v, d, vgiMin(31, kd - kv + 32));
    return vgiWideMake(lo, hi);
}

static __inline__ unsigned long long vgiWideMul(unsigned a, unsigned b) __attribute__((always_inline));

static __inline__ unsigned long long vgiWideMul(unsigned a, unsigned b)
{
    return (unsigned long long)a * b;
}

static __inline__ unsigned long long vgiWideScale(unsigned long long v, unsigned m) __attribute__((always_inline));

static __inline__ unsigned long long vgiWideScale(unsigned long long v, unsigned m)
{
    VGIWide u;
    VGIWide p;

    u.q = v;
    p.q = vgiWideMul(u.w.lo, m);
    return vgiWideJoin(p.w.hi + u.w.hi * m, p.w.lo);
}

int vgiEdgeCut(int y0, int x0, int y1, int x1, int x)
{
    unsigned long long q;
    VGIWide u;
    unsigned t;
    int h;

    if (x0 == x1 || x == x0)
        return y0;
    if (x == x1)
        return y1;
    q = vgiWideDivide(vgiWideMake(~0, ~0), x1 - x0);
    q = vgiWideScale(q, x - x0);
    u.q = q;
    t = u.w.hi >> 1;
    vgiMulsHigh(h, t, (y1 - y0) * 2);
    return y0 + h;
}
