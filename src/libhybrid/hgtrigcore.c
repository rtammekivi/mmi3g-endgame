typedef union HGWide {
    long long q;
    struct {
        unsigned lo;
        int hi;
    } w;
} HGWide;

#define hgMulu(a, b) __asm__("dmulu.l %0,%1" : : "r" (a), "r" (b))
#define hgMulHigh(hi, a, b) __asm__("dmulu.l %1,%2\n\tsts mach,%0" : "=r" (hi) : "r" (a), "r" (b))
#define hgMach(x) __asm__("sts mach,%0" : "=r" (x))
#define hgMacl(x) __asm__("sts macl,%0" : "=r" (x))
#define hgWideAll(q) __asm__("sts macl,%R0\n\tsts mach,%S0" : "=r" (q))
#define hgProductShift(hi, lo, n) __asm__("sts mach,%0\n\tshld %2,%0\n\tadd #-32,%2\n\tsts macl,%1\n\tshld %2,%1" : "=&r" (hi), "=&z" (lo), "+r" (n))
#define hgMulsWide(p, a, b) __asm__("dmuls.l %2,%3\n\tsts macl,%1\n\tsts mach,%0" : "=r" ((p).w.hi), "=r" ((p).w.lo) : "r" (a), "r" (b))
#define hgShld(x, n) __asm__("shld %1,%0" : "+r" (x), "+r" (n))

int hgSinCore(int x)
{
    HGWide p1, p2, p3, p4, p5, r;
    register long long acc __asm__("r6");
    int s = x >> 31;
    unsigned z = s ^ x;
    register unsigned a __asm__("r3") = z - s;
    register unsigned v __asm__("r5");
    int n;
    int res;

    if (a > 0x10000000)
        a = 0x20000000 - a;
    z = a << 2;
    hgMulu(0xc90fdaa2, z);
    hgWideAll(acc);
    n = 2;
    hgProductShift(z, v, n);
    a = z | v;
    hgMulHigh(z, a, a);
    hgMulHigh(a, z, a);
    hgMulsWide(p1, a, 0xd5555556);
    acc += p1.q;
    hgMulHigh(a, z, a);
    hgMulsWide(p2, a, 0x8888888);
    acc += p2.q;
    hgMulHigh(a, z, a);
    hgMulsWide(p3, a, 0xff2ff2ff);
    acc += p3.q;
    hgMulHigh(a, z, a);
    hgMulsWide(p4, a, 0xb8ef0);
    acc += p4.q;
    hgMulHigh(a, z, a);
    hgMulsWide(p5, a, 0xffff9467);
    r.q = p5.q + acc;
    res = r.w.hi;
    if (x < 0)
        res = -r.w.hi;
    return res;
}

int hgCosCore(int x)
{
    HGWide p1, p2, p3, p4, p5;
    register long long acc __asm__("r6");
    int s = x >> 31;
    unsigned z = s ^ x;
    register unsigned a __asm__("r3");
    unsigned t;
    register int n __asm__("r1");
    int res;

    x = z - s;
    z = x;
    if ((unsigned)x > 0x10000000)
        z = 0x20000000 - x;
    z <<= 3;
    hgMulHigh(z, z, 0xc90fdaa2);
    t = z + z;
    hgMulu(t, z);
    hgWideAll(acc);
    n = 1;
    hgMach(a);
    hgShld(a, n);
    n = 32 - n;
    n = -n;
    hgMacl(z);
    hgShld(z, n);
    a |= z;
    hgMulHigh(z, a, a);
    hgMulsWide(p1, z, 0xd5555555);
    acc += p1.q;
    hgMulHigh(z, z, a);
    hgMulsWide(p2, z, 0x5b05b05);
    acc += p2.q;
    hgMulHigh(z, z, a);
    hgMulsWide(p3, z, 0xff97f981);
    acc += p3.q;
    hgMulHigh(z, z, a);
    hgMulsWide(p4, z, 0x49f94);
    acc += p4.q;
    hgMulHigh(z, z, a);
    hgMulsWide(p5, z, 0xffffdc23);
    acc += p5.q;
    n = 0x40000000;
    res = (n - (int)(acc >> 32)) >> 1;
    if (x > 0x10000000)
        res = -res;
    return res;
}
