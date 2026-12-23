int hgBitsToFixed(unsigned x, int shift)
{
    register int k __asm__("r2") = shift;
    register unsigned t __asm__("r1") = x + x;
    register int e __asm__("r5") = t;
    int s;
    int m;
    unsigned u;

    e = (unsigned)e >> 24;
    if (e == 0)
        return 0;
    k += e;
    t = 0x9d;
    e = t;
    e -= k;
    u = 0x7fffff & x;
    u |= 0x800000;
    m = u << 7;
    s = (int)x >> 31;
    if (e > 31)
        e = 31;
    m >>= e;
    m += s;
    if (e < 0)
        m = 0x7fffffff;
    s ^= m;
    return s;
}
