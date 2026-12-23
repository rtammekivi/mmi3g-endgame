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
    t = 2 >> v; \
    n += t

static __inline__ int hgSame(unsigned a, unsigned b)
{
    return a == b;
}

unsigned hgFloatAdd(unsigned a, unsigned b)
{
    unsigned sd = (a ^ b) & 0x80000000u;
    unsigned sa = a & 0x80000000u;
    unsigned w, v;
    register unsigned t __asm__("r1");
    register int s __asm__("r9");
    int e, d, n, k;

    a &= 0x7fffffff;
    v = a;
    b &= 0x7fffffff;
    t = b;
    if (!(a > b)) {
        a = b;
        b = v;
        sa ^= sd;
        if ((t == v) & (sd != 0))
            return 0;
    }
    if (!(b > 0x7fffff))
        return a ^ sa;
    e = a >> 23;
    d = e - (b >> 23);
    if ((unsigned)d > 31)
        d = 31;
    t = (a & 0x7fffff) | 0x800000;
    a = t;
    s = 7;
    a <<= s;
    t = (b & 0x7fffff) | 0x800000;
    b = t << s;
    if (sd != 0) {
        w = b;
        b >>= d;
        b += !hgSame(b << d, w);
        a -= b;
        w = a;
        hgLeadingZeros(w, n);
        t = n - 1;
        e -= t;
        a <<= t;
    } else {
        b >>= d;
        a += b;
        w = a >> 31;
        e += w;
        a >>= w;
    }
    sd = sa;
    n = e;
    a >>= 7;
    t = a;
    s = 23;
    __asm__("" : "+r" (s));
    e <<= s;
    t &= 0x7fffff;
    e |= t;
    if (n > 254)
        e = 0x7f7fffff;
    e |= sd;
    k = n > 0;
    e &= -k;
    return e;
}
