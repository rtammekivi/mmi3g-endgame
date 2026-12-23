typedef struct { int x, y; } VGIVec;
typedef struct { VGIVec v; int e; } VGIScaledVec;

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

VGIScaledVec vgiScaleVec(int x, int y)
{
    VGIScaledVec r;
    VGIScaledVec s;
    VGIVec t;
    unsigned a = (x >> 31) ^ x;
    unsigned v = (y >> 31) ^ y;
    register int n __asm__("r7");
    int l, sh, xs, ys;

    v |= a;
    hgLeadingZeros(v, n);
    n -= 18;
    l = n & ~(n >> 31);
    sh = -n;
    sh &= ~(sh >> 31);
    xs = x << l;
    sh = -sh;
    ys = (y << l) >> -sh;
    t.x = xs >> -sh;
    __asm__("" : "+r" (t.x));
    s.v.x = t.x;
    s.v.y = ys;
    r.v = s.v;
    r.e = n;
    return r;
}
