static __inline__ int hgMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

int hgTrigReduce(int x)
{
    register unsigned t __asm__("r1") = (unsigned)x + x;
    register int e __asm__("r3") = t;
    int m;
    register int l __asm__("r5");
    register int r __asm__("r6");
    register long long q __asm__("r8");
    unsigned u;
    register int v __asm__("r2");
    int n, w;

    e = (unsigned)e >> 24;
    u = 0x7fffff & x;
    u |= 0x800000;
    m = u << 6;
    if (x < 0)
        m = -m;
    e -= 125;
    v = e & ~(e >> 31);
    v = hgMin(v, 63);
    l = v;
    t = -e;
    t &= ~((int)t >> 31);
    r = t;
    r += 2;
    r = hgMin(r, 31);
    t = 0x517cc191;
    __asm__("dmuls.l %2,%3\n\tsts macl,%0\n\tsts mach,%S1" : "=r" (t), "=r" (q) : "r" (m), "r" (t));
    e = (l > 31) - 1;
    n = ~e;
    w = t & n;
    w |= e & (unsigned)(q >> 32);
    t = (t >> 1) & e;
    w <<= l;
    n = 31 ^ l;
    n = -n;
    t >>= -n;
    w |= t;
    t = -r;
    return w >> -(int)t;
}
