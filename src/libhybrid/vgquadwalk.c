typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIStroker {
    char pad000[0x2c];
    int tolerance;
    int cubicTolerance;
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

void vgiQuadWalk(VGIStroker *c, VGIPair p, VGIPair a, VGIPair b, int depth)
{
    while (depth > 0) {
        int len;
        int e;
        VGIStrokeBox *box = (VGIStrokeBox *)((char *)c + 0x17c);
        VGIScaledVec u = vgiScaleVec(a);
        VGIScaledVec v = vgiScaleVec(b);
        int sum;
        int d;
        int k;
        int cross;
        int dot;
        int s;
        int n;
        int t;
        int m;
        int sign;
        int q;
        int sq;
        int x;
        int y;
        VGIPair g;
        VGIPair h1;
        VGIPair h2;
        VGIPair mid;
        VGIPair o;

        e = vgiMin(u.e, v.e);
        k = 14 - e;
        len = (v.v.x * v.v.x + v.v.y * v.v.y) >> (v.e + k);
        sum = u.v.x * v.v.y - u.v.y * v.v.x;
        cross = sum >> 14;
        d = u.v.x * v.v.x + u.v.y * v.v.y;
        dot = d >> (u.e + k);
        s = e + box->exp + v.e;
        n = vgiClampShift(s, 31) + 1;
        t = (c->tolerance * len) >> vgiClampShift(-s, 31);
        m = vgiMin(dot, len - dot);
        sign = m >> 31;
        q = cross * cross;
        q >>= 2 * (u.e - e) + n;
        sq = m * m;
        if (box->mode != 0) {
            int miter = c->miter;
            int lim = vgiMin((((sq >> 14) & ~sign) * miter) >> n, t);

            if (q < lim)
                break;
        } else {
            if (((sq >> n) & sign) + q < t)
                break;
        }
        x = p.x - box->lo.x;
        y = p.y - box->lo.y;
        g.x = x >> 31;
        g.y = y >> 31;
        x = (x ^ g.x) - (box->size.x & g.x);
        y = (y ^ g.y) - (box->size.y & g.y);
        if ((x & y) >= 0) {
            if (((x | ((a.x ^ g.x) + x) | ((b.x ^ g.x) + x)) &
                 ((y + (a.y ^ g.y)) | y | (y + (b.y ^ g.y)))) >= 0)
                break;
        }
        o = p;
        h1 = vgiPairHalf(a);
        h2 = vgiPairMid(a, b);
        mid = vgiPairMid(h1, h2);
        p = vgiPairAdd(p, mid);
        a = vgiPairSub(h2, mid);
        b = vgiPairSub(b, mid);
        depth--;
        vgiQuadWalk(c, o, h1, mid, depth);
    }
    vgiStrokeLine(c, p, b);
}
