typedef union HGWide {
    long long q;
    struct {
        unsigned lo;
        int hi;
    } w;
} HGWide;

static __inline__ __attribute__((always_inline)) long long hgWideShiftDown(long long v, int s);

static __inline__ long long hgWideShiftDown(long long v, int s)
{
    HGWide u;
    HGWide d;
    unsigned lo;
    int hi;
    int m, n, k;
    int t;

    u.q = v;
    hi = u.w.hi;
    lo = u.w.lo;
    m = 0;
    n = 0;
    if (s > 31) {
        m = -1;
        n = 31;
    }
    lo += (hi - lo) & m;
    hi >>= n;
    k = s & 31;
    t = k == 0 ? 0 : hi;
    lo >>= k;
    lo |= t << (-s & 31);
    d.w.hi = hi >> k;
    d.w.lo = lo;
    return d.q;
}

static __inline__ long long hgWideZero(void)
{
    HGWide z;

    z.w.lo = 0;
    z.w.hi = 0;
    return z.q;
}

long long hgFloatToWide(unsigned x, int scale)
{
    int s = x * 2 >> 24;
    HGWide v;
    HGWide sign;

    if (s == 0)
        return hgWideZero();
    s = 189 - (s + scale);
    v.w.hi = ((x & 0x7fffff) | 0x800000) << 7;
    v.w.lo = 0;
    sign.q = (int)x >> 31;
    if (s > 63)
        s = 63;
    v.q = hgWideShiftDown(v.q, s) + sign.q;
    if (s < 0) {
        HGWide max;

        max.w.hi = 0x7fffffff;
        max.w.lo = 0xffffffff;
        v.q = max.q;
    }
    return v.q ^ sign.q;
}
