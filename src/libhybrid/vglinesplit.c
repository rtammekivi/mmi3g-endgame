typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIRecip {
    int m;
    int r;
    int e;
} VGIRecip;

extern VGIRecip vgiRecip(unsigned x);

static __inline__ VGIPair vgiPairMake(int x, int y)
{
    VGIPair r;

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ VGIPair vgiPairAdd(VGIPair a, VGIPair b)
{
    VGIPair r;

    r.x = a.x + b.x;
    r.y = a.y + b.y;
    return r;
}

static __inline__ VGIPair vgiPairSub(VGIPair a, VGIPair b)
{
    VGIPair r;

    r.x = a.x - b.x;
    r.y = a.y - b.y;
    return r;
}

static __inline__ VGIPair vgiPairAnd(VGIPair a, VGIPair b)
{
    VGIPair r;

    r.x = a.x & b.x;
    r.y = a.y & b.y;
    return r;
}

static __inline__ VGIPair vgiPairSign(VGIPair v)
{
    VGIPair r;

    r.x = v.x >> 31;
    r.y = v.y >> 31;
    return r;
}



static __inline__ int vgiMin(int a, int b)
{
    if (b > a)
        b = a;
    return b;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b < a)
        b = a;
    return b;
}

static __inline__ int vgiNonNegative(int x)
{
    return x & ~(x >> 31);
}

static __inline__ int vgiShift(int v, int e)
{
    v <<= vgiNonNegative(e);
    return v >> vgiNonNegative(-e);
}

static __inline__ VGIPair vgiPairClamp31(int a, int b)
{
    VGIPair r;
    int x = vgiMin(a, 31);
    int y = vgiMin(b, 31);

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ VGIPair vgiPairFrom(int e, VGIPair n)
{
    VGIPair r;
    int x = e - n.x;
    int y = e - n.y;

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ int vgiClampShl(int v, int limit, int lim, int s)
{
    if (v < -lim)
        return -limit;
    if (v > lim)
        return limit;
    return v << s;
}

int vgiLineSplit(VGIPair *out, VGIPair a, int sa, VGIPair b, int sb, int limit, int flag)
{
    VGIRecip kx;
    VGIRecip ky;
    VGIPair nn;
    int e;
    VGIPair kk;
    VGIPair p;
    VGIPair q;
    int lim;
    VGIPair s0;
    VGIPair s1;
    VGIPair d;
    VGIPair s;
    VGIPair m;
    VGIPair lo;
    VGIPair hi;
    VGIPair k;
    VGIPair sh;
    int g;
    int n;

    nn = vgiPairClamp31(sa, sb);
    e = vgiMax(nn.x, nn.y);
    kk = vgiPairFrom(e, nn);
    p = vgiPairMake(a.x >> kk.x, a.y >> kk.x);
    q = vgiPairMake(b.x >> kk.y, b.y >> kk.y);
    lim = limit >> e;
    s0 = vgiPairMake(p.x << e, p.y);
    s1 = vgiPairMake(q.x << e, q.y);
    d = vgiPairSub(q, p);
    s = vgiPairSign(d);
    m = vgiPairAnd(d, s);
    lo = vgiPairAdd(p, m);
    hi = vgiPairSub(q, m);
    if (lo.x >= -lim && lo.y >= -lim && hi.x <= lim && hi.y <= lim) {
        out[0] = vgiPairMake(s0.x, s0.y << e);
        out[1] = vgiPairMake(s1.x, s1.y << e);
        return 2;
    }
    if (flag == 0 && (hi.x < -lim || hi.y < -lim || lo.x > lim || lo.y > lim))
        return 0;
    kx = vgiRecip((d.x ^ s.x) - s.x);
    ky = vgiRecip((d.y ^ s.y) - s.y);
    k.x = (kx.m * ky.r) >> 13;
    k.y = (kx.r * ky.m) >> 13;
    sh.x = -15 - kx.e;
    sh.y = -15 - ky.e;
    g = s.x ^ s.y;
    if (hi.x < -lim) {
        s0 = s1 = vgiPairMake(-limit, q.y - (d.y & s.x));
    } else if (lo.x < -lim) {
        int y = p.y - (vgiShift(vgiShift(p.x + lim, kx.e) * k.y, sh.y) ^ g) + g;

        if (s.x != 0)
            s1 = vgiPairMake(-limit, y);
        else
            s0 = vgiPairMake(-limit, y);
    }
    if (lo.x > lim) {
        s0 = s1 = vgiPairMake(limit, p.y + (d.y & s.x));
    } else if (hi.x > lim) {
        int y = p.y + (vgiShift(vgiShift(lim - p.x, kx.e) * k.y, sh.y) ^ g) - g;

        if (s.x != 0)
            s0 = vgiPairMake(limit, y);
        else
            s1 = vgiPairMake(limit, y);
    }
    if (lo.x < -lim || hi.x > lim) {
        int t = (s1.y - s0.y) & s.y;

        lo.y = s0.y + t;
        hi.y = s1.y - t;
    }
    s0.y <<= e;
    s1.y <<= e;
    if (hi.y <= -lim) {
        s0 = s1 = vgiPairMake(s1.x + ((s0.x - s1.x) & s.y), -limit);
    } else if (lo.y < -lim) {
        int x = p.x - (vgiShift(vgiShift(p.y + lim, ky.e) * k.x, sh.x) ^ g) + g;

        x = vgiClampShl(x, limit, lim, e);
        if (s.y != 0)
            s1 = vgiPairMake(x, -limit);
        else
            s0 = vgiPairMake(x, -limit);
    }
    if (lo.y > lim) {
        s0 = s1 = vgiPairMake(s0.x + ((s1.x - s0.x) & s.y), limit);
    } else if (hi.y > lim) {
        int x = p.x + (vgiShift(vgiShift(lim - p.y, ky.e) * k.x, sh.x) ^ g) - g;

        x = vgiClampShl(x, limit, lim, e);
        if (s.y != 0)
            s0 = vgiPairMake(x, limit);
        else
            s1 = vgiPairMake(x, limit);
    }
    n = 0;
    if (flag != 0) {
        int l = limit >> nn.x;
        VGIPair c;

        c.x = vgiClampShl(a.x, limit, l, nn.x);
        c.y = vgiClampShl(a.y, limit, l, nn.x);

        if (c.x != s0.x || c.y != s0.y)
            out[n++] = c;
    }
    out[n++] = s0;
    if (s1.x != s0.x || s1.y != s0.y)
        out[n++] = s1;
    if (flag != 0) {
        int l = limit >> nn.y;
        VGIPair c;

        c.x = vgiClampShl(b.x, limit, l, nn.y);
        c.y = vgiClampShl(b.y, limit, l, nn.y);

        if (c.x != s1.x || c.y != s1.y)
            out[n++] = c;
    }
    return n > 1 ? n : 0;
}
