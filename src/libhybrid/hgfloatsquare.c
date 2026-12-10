unsigned hgFloatSquare(unsigned x)
{
    register unsigned m __asm__("r2") = x << 8;
    register unsigned k __asm__("r3") = 0x80000000u;
    union { unsigned long long q; unsigned w[2]; } p;
    register unsigned hi __asm__("r0");
    int e;
    unsigned s;

    m |= k;
    p.q = (unsigned long long)m * m;
    hi = p.w[1];
    __asm__ ("" : "+r" (hi));
    e = (int)(((x + x) >> 23) & ~1u) - 127;
    s = hi >> 31;
    e += s;
    hi = (hi << (2 - s)) >> 9;
    if (e <= 0) {
        hi = 0;
        e = 0;
    }
    hi |= e << 23;
    if (e > 254)
        hi = 0x7f7fffff;
    return hi;
}
