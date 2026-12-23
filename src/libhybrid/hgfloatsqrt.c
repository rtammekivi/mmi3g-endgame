#define hgMulsHigh(hi, a, b) __asm__("dmuls.l %1,%2\n\tsts mach,%0" : "=r" (hi) : "r" (a), "r" (b))

extern const int hgRsqrtTable[][3] __asm__("d_0004a080") __attribute__((visibility("hidden")));
extern const int hgSqrtTable[][3] __asm__("d_00049d80") __attribute__((visibility("hidden")));

unsigned hgFloatRsqrt(int x)
{
    register int r __asm__("r1") = 0;
    register int e __asm__("r5");
    register int k __asm__("r6");
    register const int *t __asm__("r7");
    int odd, m;
    register unsigned u __asm__("r2");

    if (r >= x)
        return 0;
    r = x;
    r += r;
    r = (unsigned)r >> 24;
    e = r;
    e -= 126;
    odd = (e & 1) ^ 1;
    r = e;
    r >>= 1;
    e = odd;
    e -= r;
    e += 126;
    k = 0x7fffff;
    m = x & k;
    t = hgRsqrtTable[((unsigned)m >> 17) + (odd << 6)];
    m = (m << 7) | 0x40000000;
    r = t[0];
    hgMulsHigh(r, r, m);
    r += t[1];
    hgMulsHigh(m, r, m);
    r = t[2];
    r += m;
    r >>= 2 - (odd + odd);
    u = e;
    u <<= 23;
    r &= k;
    return u | r;
}

unsigned hgFloatSqrt(int x)
{
    register int r __asm__("r1");
    register int e __asm__("r5");
    register int k __asm__("r6");
    register const int *t __asm__("r7");
    register int q __asm__("r4");
    int odd, m, a;

    if (!(x > 0))
        return 0;
    e = (unsigned)x >> 23;
    k = 0x7fffff;
    m = x & k;
    odd = (e & 1) ^ 1;
    e -= 125;
    r = e;
    r >>= 1;
    e = r;
    e += 126;
    t = hgSqrtTable[((unsigned)m >> 18) + (odd << 5)];
    m = (m << 7) | 0x40000000;
    r = t[0];
    hgMulsHigh(r, r, m);
    a = t[1];
    q = r;
    q += a;
    hgMulsHigh(m, q, m);
    r = t[2];
    q = m;
    q += r;
    q >>= 3 - (odd + odd);
    q &= k;
    r = e;
    r <<= 23;
    return q | r;
}
