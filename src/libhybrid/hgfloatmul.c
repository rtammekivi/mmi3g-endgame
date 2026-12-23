#define hgMulHigh(hi, a, b) __asm__("dmulu.l %1,%2\n\tsts mach,%0" : "=r" (hi) : "r" (a), "r" (b))

unsigned hgFloatMul(unsigned a, unsigned b)
{
    unsigned s = a ^ b;
    register unsigned ma __asm__("r2") = a << 8;
    register unsigned k __asm__("r3") = 0x80000000u;
    register unsigned mb __asm__("r1");
    unsigned hi;
    int eb;
    unsigned n;
    int pos;

    ma |= k;
    mb = b << 8;
    mb |= k;
    hgMulHigh(hi, ma, mb);
    a = (a + a) >> 24;
    if (a == 0)
        a = -256;
    b += b;
    if (b != 0)
        eb = b >> 24;
    else
        eb = -256;
    a += eb;
    a -= 127;
    n = hi >> 31;
    a += n;
    hi = (hi << (2 - n)) >> 9;
    hi |= a << 23;
    if ((int)a > 254)
        hi = 0x7f7fffff;
    hi |= 0x80000000u & s;
    pos = (int)a > 0;
    hi &= -pos;
    return hi;
}
