#define hgLeadingZeros(v, n, t) \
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
    v = -v; \
    t = 2; \
    t = (int)t >> -v; \
    n += t

unsigned hgFrac(unsigned x)
{
    register unsigned t __asm__("r1") = x + x;
    register int e __asm__("r3") = t;
    register unsigned v __asm__("r2");
    register unsigned m __asm__("r7");
    register int n __asm__("r7");
    unsigned q;

    e = (unsigned)e >> 24;
    if (e > 0x95)
        return 0;
    if (e <= 126) {
        t = 0x80000000u;
        if (t >= x)
            return x;
        if (e <= 102)
            return 0x3f800000;
        t = 0x7fffff & x;
        t |= 0x800000;
        t <<= 8;
        v = e;
        v -= 127;
        t <<= v;
        v = 0x80000000u;
        x = v;
        x -= t;
        v = x;
        hgLeadingZeros(v, n, t);
        e = 127 - n;
        t = -n;
        m = x;
        v = t;
        v += 8;
        q = m;
        if ((int)v < 0)
            q <<= -v;
        else
            q = x >> v;
        t = e;
        t <<= 23;
        v = 0x7fffff;
        v &= q;
        return t | v;
    }
    t = e;
    t -= 126;
    m = x;
    m <<= t;
    if ((int)x < 0)
        m = -m;
    m &= 0xfffffe;
    if (m == 0)
        return 0;
    v = m;
    hgLeadingZeros(v, e, t);
    e -= 8;
    t = 126 - e;
    v = m;
    v <<= e;
    t <<= 23;
    v &= 0x7fffff;
    return t | v;
}
