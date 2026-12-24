typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIStroker {
    char pad000[0xfc];
    int dashExp;
    char pad100[0x12c - 0x100];
    VGIPair prev;
    char pad134[0x14c - 0x134];
    VGIPair srcStart;
    char pad154[0x160 - 0x154];
    VGIPair first;
    char pad168[0x1bc - 0x168];
    int flags;
    int dashLeft;
    VGIPair start;
    int flag;
    VGIPair scale;
    int length;
    int offset;
    VGIPair base;
    VGIPair lead;
    VGIPair last;
    int lastExp;
    int started;
    VGIPair dir;
} VGIStroker;

typedef struct VGIScaledVec {
    VGIPair v;
    int e;
} VGIScaledVec;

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

extern VGIScaledVec vgiScaleVec(VGIPair v);
extern int vgiInvLength(VGIScaledVec v);
extern VGIPair vgiNormalize(VGIPair v);
extern int vgiChecked(VGIStroker *c, int n);
extern int vgiSlotNext(VGIStroker *c);
extern int vgiMapPoint(VGIStroker *c, VGIPair p);
extern void vgiStrokeFlush(VGIStroker *c, int n);
extern void vgiStrokeCap(VGIStroker *c, int start, int cap);
extern void vgiStrokeJoin(VGIStroker *c, VGIPair n);
extern void vgiEdgeSet(VGIStroker *c, VGIPair p, VGIPair s);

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

static __inline__ VGIPair vgiPairShrEach(VGIPair v, VGIPair s)
{
    VGIPair r;
    int x = v.x >> s.x;
    int y = v.y >> s.y;

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ VGIPair vgiPairDeltaShrEach(VGIPair a, VGIPair b, VGIPair s)
{
    VGIPair r;
    int x = (b.x - a.x) >> s.x;
    int y = (b.y - a.y) >> s.y;

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ VGIPair vgiPairTurnShrEach(VGIPair v, VGIPair s)
{
    VGIPair r;
    int x = -v.y >> s.y;
    int y = v.x >> s.x;

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ VGIPair vgiPairShl(VGIPair v, int s)
{
    VGIPair r;

    r.x = v.x << s;
    r.y = v.y << s;
    return r;
}

static __inline__ VGIPair vgiPairLerp0(VGIPair a, int t)
{
    VGIPair r;

    r.x = a.x - (a.x >> 14) * t;
    r.y = a.y - (a.y >> 14) * t;
    return r;
}

static __inline__ VGIPair vgiPairLerp(VGIPair a, VGIPair b, int t)
{
    VGIPair r;

    r.x = b.x + ((a.x - b.x) >> 14) * t;
    r.y = b.y + ((a.y - b.y) >> 14) * t;
    return r;
}

static __inline__ VGIPair vgiPairAddShr(VGIPair a, VGIPair b, int s)
{
    VGIPair r;
    int x = b.x >> s;
    int y = b.y >> s;

    r.x = a.x + x;
    r.y = a.y + y;
    return r;
}

static __inline__ int vgiNonNegative(int x)
{
    return x & ~(x >> 31);
}

static __inline__ VGIPair vgiPairShift(VGIPair v, int e)
{
    VGIPair r;
    int l = vgiNonNegative(e);
    int n = vgiNonNegative(-e);
    int x = (v.x << l) >> n;
    int y = (v.y << l) >> n;

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ VGIPair vgiScaledVecPair(const VGIScaledVec *o)
{
    VGIPair r;

    r.x = o->v.x;
    r.y = o->v.y;
    return r;
}

static __inline__ int vgiIntBits(int x)
{
    return x ^ (x >> 31);
}

static __inline__ unsigned vgiPairBits(VGIPair v)
{
    return vgiIntBits(v.x) | vgiIntBits(v.y);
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

void vgiStrokeCurve(VGIStroker *c, VGIPair o, int depth, VGIPair p1, VGIPair p2, VGIPair p3, int l0, int l2)
{
    VGIScaledVec w;
    int len;
    int s;
    int left;

    for (;;) {
        int l1;
        int l3;
        int half;
        VGIPair from;
        VGIPair h1;
        VGIPair h2;
        VGIPair h3;
        VGIPair k1;
        VGIPair k2;
        VGIPair mid;

        w = vgiScaleVec(vgiPairDeltaShrEach(p1, p2, c->scale));
        l1 = vgiInvLength(w);
        w = vgiScaleVec(vgiPairShrEach(p3, c->scale));
        l3 = vgiInvLength(w);
        len = l0;
        len += l1;
        len += l2;
        len += l3;
        len >>= 1;
        if (depth <= 0 || len - l3 <= c->length)
            break;
        from = o;
        h1 = vgiPairHalf(p1);
        half = l0 >> 1;
        h2 = vgiPairMid(p1, p2);
        h3 = vgiPairMid(p2, p3);
        k2 = vgiPairMid(h2, h3);
        k1 = vgiPairMid(h1, h2);
        mid = vgiPairMid(k1, k2);
        o = vgiPairAdd(o, mid);
        p1 = vgiPairSub(k2, mid);
        p2 = vgiPairSub(h3, mid);
        p3 = vgiPairSub(p3, mid);
        w = vgiScaleVec(vgiPairDeltaShrEach(k1, mid, c->scale));
        l0 = vgiInvLength(w);
        l2 >>= 1;
        depth--;
        vgiStrokeCurve(c, from, depth, h1, k1, mid, half, l0);
    }
    c->offset += 0x40 << depth;
    s = vgiMin(c->dashExp - c->flag, 31);
    left = len + (c->dashLeft >> s);
    while (vgiChecked(c, left)) {
        int step = 0x2000;
        int a = left - len;
        int b = l0 + a;
        int e = left - l2;
        int d = left;
        int t = 0;
        unsigned v;
        int n;
        VGIPair point;
        VGIPair tangent;
        VGIPair normal;

        while (step != 0 && vgiMax(-a, d) > c->length) {
            int ab = (b + a) >> 1;
            int bc = (e + b) >> 1;
            int cd = (d + e) >> 1;
            int abc = (bc + ab) >> 1;
            int bcd = (cd + bc) >> 1;
            int m = (bcd + abc) >> 1;

            if (m > 0) {
                t += step;
                b = ab;
                e = abc;
                d = m;
            } else {
                a = m;
                b = bcd;
                e = cd;
            }
            step >>= 1;
        }
        v = vgiPairBits(p1) | vgiPairBits(p2) | vgiPairBits(p3);
        hgLeadingZeros(v, n);
        n -= 2;
        n = vgiNonNegative(n);
        {
            VGIPair a1 = vgiPairShl(p1, n);
            VGIPair a2 = vgiPairShl(p2, n);
            VGIPair a3 = vgiPairShl(p3, n);
            VGIPair b1 = vgiPairLerp0(a1, t);
            VGIPair b2 = vgiPairLerp(a1, a2, t);
            VGIPair b3 = vgiPairLerp(a2, a3, t);
            VGIPair c1 = vgiPairLerp(b1, b2, t);
            VGIPair c2 = vgiPairLerp(b2, b3, t);
            VGIPair d1 = vgiPairLerp(c1, c2, t);
            VGIPair dir = vgiPairSub(c2, c1);

            point = vgiPairAddShr(o, d1, n);
            tangent = vgiPairShift(dir, 8 - depth - n);
            w = vgiScaleVec(vgiPairTurnShrEach(dir, c->scale));
            normal = vgiNormalize(vgiScaledVecPair(&w));
        }
        if (c->flags & 1) {
            c->offset = t >> (8 - depth);
            c->base = point;
            c->lead = tangent;
            c->prev = point;
            c->srcStart = c->start;
            vgiStrokeFlush(c, 1);
            c->dir = normal;
            vgiStrokeCap(c, vgiMapPoint(c, c->first), 1);
        } else {
            c->offset -= t >> (8 - depth);
            vgiEdgeSet(c, point, tangent);
            if (c->started != 0) {
                vgiStrokeJoin(c, normal);
                vgiStrokeCap(c, 0, 1);
            }
        }
        left -= vgiSlotNext(c) >> s;
    }
    c->dashLeft = left << s;
}
