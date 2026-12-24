typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIStroker {
    char pad000[0x2c];
    int quadTolerance;
    int tolerance;
    char pad034[0xa8 - 0x34];
    int miter;
    char pad0ac[0x17c - 0xac];
} VGIStroker;

typedef struct VGIStrokeBox {
    int unk00[4];
    VGIPair lo;
    VGIPair size;
    int exp;
    int mode;
} VGIStrokeBox;

typedef struct VGIScaledVec {
    VGIPair v;
    int e;
} VGIScaledVec;

extern VGIScaledVec vgiScaleVec(VGIPair v);
extern void vgiStrokeLine(VGIStroker *c, VGIPair a, VGIPair b);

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

static __inline__ VGIPair vgiPairHalf(VGIPair v)
{
    VGIPair r;
    int x = v.x + 1;
    int y = v.y + 1;

    r.x = x >> 1;
    r.y = y >> 1;
    return r;
}

static __inline__ VGIPair vgiPairMid(VGIPair a, VGIPair b)
{
    VGIPair r;

    r.x = (a.x + b.x + 1) >> 1;
    r.y = (a.y + b.y + 1) >> 1;
    return r;
}

static __inline__ int vgiMin(int a, int b)
{
    if (b > a)
        b = a;
    return b;
}

static __inline__ int vgiClampShift(int s, int max)
{
    s &= -(s >= 0);
    if (s > max)
        s = max;
    return s;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b < a)
        b = a;
    return b;
}

void vgiCubicWalk(VGIStroker *c, VGIPair p, VGIPair a, VGIPair b, VGIPair d, int depth)
{
    while (depth > 0) {
        int len;
        int e;
        VGIStrokeBox *box = (VGIStrokeBox *)((char *)c + 0x17c);
        VGIScaledVec u = vgiScaleVec(a);
        VGIScaledVec v = vgiScaleVec(b);
        VGIScaledVec w = vgiScaleVec(d);
        int sum;
        int k;
        int cross0;
        int cross1;
        int dot0;
        int dot1;
        int s;
        int n;
        int t;
        int m0;
        int m1;
        int sign0;
        int sign1;
        int q0;
        int q1;
        int sq0;
        int sq1;
        int x;
        int y;
        VGIPair g;
        VGIPair h1;
        VGIPair h2;
        VGIPair h3;
        VGIPair k1;
        VGIPair k2;
        VGIPair mid;
        VGIPair o;

        e = vgiMin(vgiMin(u.e, v.e), w.e);
        k = 14 - e;
        sum = w.v.x * w.v.x + w.v.y * w.v.y;
        len = sum >> (w.e + k);
        cross0 = (u.v.x * w.v.y - u.v.y * w.v.x) >> 14;
        cross1 = (v.v.x * w.v.y - v.v.y * w.v.x) >> 14;
        dot0 = u.v.x * w.v.x + u.v.y * w.v.y;
        dot0 >>= u.e + k;
        dot1 = v.v.x * w.v.x + v.v.y * w.v.y;
        dot1 >>= v.e + k;
        s = e + box->exp + w.e;
        n = vgiClampShift(s, 31) + 1;
        t = (c->tolerance * len) >> vgiClampShift(-s, 31);
        m0 = vgiMin(dot0, len - dot0);
        m1 = vgiMin(dot1, len - dot1);
        sign0 = m0 >> 31;
        sign1 = m1 >> 31;
        q0 = cross0 * cross0;
        q0 >>= 2 * (u.e - e) + n;
        q1 = cross1 * cross1;
        q1 >>= 2 * (v.e - e) + n;
        sq0 = m0 * m0;
        sq1 = m1 * m1;
        if (box->mode != 0) {
            int miter = c->miter;
            int lim0 = vgiMin((((sq0 >> 14) & ~sign0) * miter) >> n, t);
            int lim1 = vgiMin((((sq1 >> 14) & ~sign1) * miter) >> n, t);

            if ((q0 < lim0) & (q1 < lim1))
                break;
        } else {
            if (vgiMax(((sq0 >> n) & sign0) + q0, ((sq1 >> n) & sign1) + q1) < t)
                break;
        }
        x = p.x - box->lo.x;
        y = p.y - box->lo.y;
        g.x = x >> 31;
        g.y = y >> 31;
        x = (x ^ g.x) - (box->size.x & g.x);
        y = (y ^ g.y) - (box->size.y & g.y);
        if ((x & y) >= 0) {
            if (((x | ((a.x ^ g.x) + x) | ((b.x ^ g.x) + x) | ((d.x ^ g.x) + x)) &
                 (y | ((a.y ^ g.y) + y) | ((b.y ^ g.y) + y) | ((d.y ^ g.y) + y))) >= 0)
                break;
        }
        o = p;
        h1 = vgiPairHalf(a);
        h2 = vgiPairMid(a, b);
        h3 = vgiPairMid(b, d);
        k2 = vgiPairMid(h2, h3);
        k1 = vgiPairMid(h1, h2);
        mid = vgiPairMid(k1, k2);
        p = vgiPairAdd(p, mid);
        a = vgiPairSub(k2, mid);
        b = vgiPairSub(h3, mid);
        d = vgiPairSub(d, mid);
        depth--;
        vgiCubicWalk(c, o, h1, k1, mid, depth);
    }
    vgiStrokeLine(c, p, d);
}
