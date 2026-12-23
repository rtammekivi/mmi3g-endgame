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

int vgiFixedBatch(VGIVec *dst, const VGIVec *src, int count, int bits, int limit)
{
    unsigned o = 0;
    unsigned v;
    register int n __asm__("r7");
    int e, i, k;

    for (i = count - 1; i >= 0; i--) {
        int x = src[i].x;
        int y = src[i].y;

        n = (x >> 31) ^ x;
        n |= (y >> 31) ^ y;
        o |= n;
    }
    v = o;
    hgLeadingZeros(v, n);
    n += bits;
    n -= 32;
    e = limit;
    if (e > n)
        e = n;
    if (e >= 0) {
        for (i = count - 1; i >= 0; i--) {
            unsigned off = i * sizeof(VGIVec);
            VGIVec *d = (VGIVec *)(off + (unsigned)dst);
            const VGIVec *s = (const VGIVec *)(off + (unsigned)src);
            int x = s->x;
            int y = s->y;
            VGIVec t;

            t.x = x << e;
            t.y = y << e;
            *d = t;
        }
    } else {
        register int s __asm__("r2") = -e;

        k = 31;
        if (k > s)
            k = s;
        for (i = count - 1; i >= 0; i--) {
            unsigned off = i * sizeof(VGIVec);
            VGIVec *d = (VGIVec *)(off + (unsigned)dst);
            const VGIVec *s = (const VGIVec *)(off + (unsigned)src);
            int x = s->x;
            int y = s->y;
            VGIVec t;

            t.x = x >> k;
            t.y = y >> k;
            *d = t;
        }
    }
    return e;
}
