typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIStroker {
    char pad000[0x78];
    int xx, xy, yx, yy;
    int unk88;
    int flip;
    int shift;
    int round;
    char pad098[0x1a4 - 0x98];
    int fill;
    char pad1a8[0x200 - 0x1a8];
    VGIPair dir;
    VGIPair startNormal;
    VGIPair startLeft;
    VGIPair startRight;
} VGIStroker;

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

extern void vgiForwardTarget(VGIStroker *c, VGIPair a, VGIPair b);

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

static __inline__ VGIPair vgiPairMid(VGIPair a, VGIPair b)
{
    VGIPair r;

    r.x = (a.x + b.x + 1) >> 1;
    r.y = (a.y + b.y + 1) >> 1;
    return r;
}

static __inline__ VGIPair vgiPairShr(VGIPair v, int s)
{
    VGIPair r;

    r.x = v.x >> s;
    r.y = v.y >> s;
    return r;
}

static __inline__ VGIPair vgiPairShl(VGIPair v, int s)
{
    VGIPair r;

    r.x = v.x << s;
    r.y = v.y << s;
    return r;
}

static __inline__ unsigned vgiPairBits(VGIPair v)
{
    return ((v.x >> 31) ^ v.x) | ((v.y >> 31) ^ v.y);
}

static __inline__ VGIPair vgiStrokeOffset(VGIStroker *c, VGIPair p)
{
    VGIPair r;

    r.x = (c->xx * p.x + c->xy * p.y + c->round) >> c->shift;
    r.y = (c->yx * p.x + c->yy * p.y + c->round) >> c->shift;
    return r;
}

static __inline__ int vgiMin(int a, int b)
{
    if (b > a)
        b = a;
    return b;
}

void vgiStrokeJoinEnd(VGIStroker *c)
{
    VGIPair m = vgiStrokeOffset(c, c->dir);
    VGIPair a = vgiPairAdd(c->startNormal, m);
    VGIPair b = vgiPairSub(c->startNormal, m);
    int left = 1;
    int right = 1;

    if (c->fill != 0) {
        VGIPair da = vgiPairSub(a, c->startLeft);
        VGIPair db = vgiPairSub(b, c->startRight);
        unsigned v = vgiPairBits(da) | vgiPairBits(db);

        if ((int)v > (1 << c->shift) - 1) {
            int n;
            int e;
            int k;

            hgLeadingZeros(v, n);
            e = -n;
            v = vgiPairBits(m);
            hgLeadingZeros(v, n);
            k = e - n + 34;
            if (k > 0) {
                VGIPair u;

                k = vgiMin(k, 31);
                m = vgiPairShr(m, k);
                u = vgiPairShl(m, k);
                a = vgiPairAdd(u, c->startNormal);
                b = vgiPairSub(c->startNormal, u);
                da = vgiPairSub(a, c->startLeft);
                db = vgiPairSub(b, c->startRight);
            }
        }
        left = da.x * m.y >= da.y * m.x;
        right = db.x * m.y >= db.y * m.x;
    }
    if (left) {
        vgiForwardTarget(c, c->startLeft, a);
    } else {
        VGIPair l = c->startLeft;
        VGIPair r = c->startRight;
        VGIPair mid = vgiPairMid(l, r);

        vgiForwardTarget(c, a, l);
        vgiForwardTarget(c, c->startLeft, c->startNormal);
        vgiForwardTarget(c, c->startLeft, c->startNormal);
        vgiForwardTarget(c, c->startNormal, mid);
        vgiForwardTarget(c, c->startNormal, mid);
        vgiForwardTarget(c, mid, a);
        vgiForwardTarget(c, mid, a);
    }
    if (right) {
        vgiForwardTarget(c, b, c->startRight);
    } else {
        VGIPair l = c->startLeft;
        VGIPair r = c->startRight;
        VGIPair mid = vgiPairMid(l, r);

        vgiForwardTarget(c, r, b);
        vgiForwardTarget(c, c->startNormal, c->startRight);
        vgiForwardTarget(c, c->startNormal, c->startRight);
        vgiForwardTarget(c, mid, c->startNormal);
        vgiForwardTarget(c, mid, c->startNormal);
        vgiForwardTarget(c, b, mid);
        vgiForwardTarget(c, b, mid);
    }
    c->startLeft = a;
    c->startRight = b;
}
