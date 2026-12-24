typedef union HGWide {
    long long q;
    struct {
        unsigned lo;
        int hi;
    } w;
} HGWide;

static __inline__ long long hgWideAbs(long long v)
{
    if (v < 0)
        return -v;
    return v;
}

static __inline__ int hgWideClz(long long v) __attribute__((always_inline));

static __inline__ int hgWideClz(long long v)
{
    HGWide u;
    unsigned x;
    int n;
    int k;

    u.q = v;
    x = u.w.hi;
    n = 0;
    if (x == 0) {
        x = u.w.lo;
        n = 32;
    }
    k = 0;
    if (x <= 0xffff)
        k = 16;
    else
        x >>= 16;
    if (x <= 0xff)
        k += 8;
    else
        x >>= 8;
    if (x <= 15)
        k += 4;
    else
        x >>= 4;
    if (x <= 3)
        k += 2;
    else
        x >>= 2;
    k += 2 >> x;
    return n + k;
}

static __inline__ unsigned hgWideShift(int k, unsigned high, unsigned low)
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

static __inline__ unsigned hgFloatPack(unsigned sign, int e, unsigned m)
{
    unsigned r = e << 23 | (m & 0x7fffff);

    if (e > 254)
        r = 0x7f7fffff;
    r |= sign;
    r &= -(e > 0);
    return r;
}

unsigned hgWideToFloat(long long v, int e)
{
    HGWide u;
    unsigned sign;
    unsigned m;
    int s;

    {
        HGWide w;
        unsigned x;

        w.q = v;
        x = w.w.hi;
        sign = x & 0x80000000;
        x |= w.w.lo;
        if (x == 0)
            return 0;
    }
    if (e > 254)
        return sign | 0x7f7fffff;
    u.q = hgWideAbs(v);
    s = 8 - hgWideClz(u.q);
    if (s >= 0)
        m = (unsigned)u.w.hi >> s;
    else
        m = hgWideShift(-s, u.w.hi, u.w.lo);
    return hgFloatPack(sign, e += s + 182, m);
}
