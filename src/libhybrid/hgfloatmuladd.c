#define hgMulHigh(hi, a, b) __asm__("dmulu.l %1,%2\n\tsts mach,%0" : "=r" (hi) : "r" (a), "r" (b))

#define hgLeadingZeros(v, n) \
    n = 0; \
    if (v <= 0xffff) \
        n = 16; \
    else \
        v >>= 16; \
    if (v <= 0xff) \
        n += 8; \
    else \
        v >>= 8; \
    if (v <= 15) \
        n += 4; \
    else \
        v >>= 4; \
    if (v <= 3) \
        n += 2; \
    else \
        v >>= 2; \
    n += 2 >> v

static __inline__ int hgSame(unsigned a, unsigned b)
{
    return a == b;
}

unsigned hgFloatMulAdd(unsigned a, unsigned b, unsigned c)
{
    unsigned sp = (a ^ b) & 0x80000000u;
    unsigned sd = (sp ^ c) & 0x80000000u;
    unsigned m, mb, w, r;
    register unsigned ma __asm__("r2");
    register unsigned t __asm__("r1");
    int e, d, n, k;

    a &= 0x7fffffff;
    b &= 0x7fffffff;
    if ((a == 0) | (b == 0))
        return c;
    ma = ((a & 0x7fffff) | 0x800000) << 1;
    mb = ((b & 0x7fffff) | 0x800000) << 8;
    hgMulHigh(m, ma, mb);
    w = m >> 24;
    e = (a >> 23) + (b >> 23) + w - 127;
    if (e <= 0)
        return c;
    m >>= w;
    m &= 0x7fffff;
    a = e << 23;
    a |= m;
    if (e > 254)
        a = 0x7f7fffff;
    c &= 0x7fffffff;
    if (!(c > 0x7fffff))
        return a ^ sp;
    if ((a == c) & (sd != 0))
        return 0;
    if (a < c) {
        t = a;
        a = c;
        c = t;
        sp ^= sd;
    }
    e = a >> 23;
    d = e - (c >> 23);
    if ((unsigned)d > 31)
        d = 31;
    t = (a & 0x7fffff) | 0x800000;
    m = t << 7;
    t = (c & 0x7fffff) | 0x800000;
    c = t << 7;
    if (sd != 0) {
        w = c;
        c >>= d;
        c += !hgSame(c << d, w);
        m -= c;
        w = m;
        hgLeadingZeros(w, n);
        w = n - 1;
        e -= w;
        m <<= w;
    } else {
        c >>= d;
        m += c;
        w = m >> 31;
        e += w;
        m >>= w;
    }
    c = sp;
    n = e;
    m >>= 7;
    t = m;
    r = e << 23;
    t &= 0x7fffff;
    r |= t;
    if (e > 254)
        r = 0x7f7fffff;
    r |= c;
    k = n > 0;
    r &= -k;
    return r;
}
