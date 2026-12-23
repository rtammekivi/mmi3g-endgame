#define hgMulHigh(hi, a, b) __asm__("dmulu.l %1,%2\n\tsts mach,%0" : "=r" (hi) : "r" (a), "r" (b))
#define hgMul(lo, a, b) __asm__("mul.l %1,%2\n\tsts macl,%0" : "=r" (lo) : "r" (a), "r" (b))

extern const unsigned char hgReciprocalTable[] __asm__("d_00049c80") __attribute__((visibility("hidden")));

unsigned hgFloatDiv(unsigned a, unsigned b)
{
    unsigned s, r, c, h;
    register unsigned u __asm__("r0");
    register unsigned t __asm__("r1");
    register unsigned x __asm__("r2");
    register unsigned mb __asm__("r3");
    register unsigned ma __asm__("r4");
    register unsigned y __asm__("r5");
    int e, k;

    if (a + a == 0 || b + b == 0)
        return 0;
    s = (a ^ b) & 0x80000000u;
    x = (a + a) >> 24;
    t = (b + b) >> 24;
    e = x - t + 127;
    x = 0x7fffff;
    t = a;
    t &= x;
    h = 0x800000;
    ma = t;
    ma |= h;
    mb = b & x;
    if (mb != 0) {
        mb |= h;
        mb <<= 8;
        x = hgReciprocalTable[(unsigned char)(mb >> 23)];
        t = mb >> 8;
        hgMul(u, t, x);
        u = ~u;
        t = u;
        t >>= 16;
        hgMul(y, t, x);
        y >>= 7;
        t = mb >> 16;
        hgMul(u, t, y);
        u = ~u;
        u >>= 15;
        hgMul(y, u, y);
        hgMulHigh(t, y, mb);
        u = ~t;
        hgMulHigh(t, y, u);
        x = ma;
        x += x;
        t += t;
        t |= 0x80000000u;
        hgMulHigh(ma, x, t);
        t = ma >> 24;
        e += t;
        e -= 1;
        t = -t;
        ma >>= -t;
    }
    c = s;
    k = e;
    r = e << 23;
    t = 0x7fffff;
    t &= ma;
    r |= t;
    if (e > 254)
        r = 0x7f7fffff;
    r |= c;
    t = k > 0;
    t = -t;
    r &= t;
    return r;
}
