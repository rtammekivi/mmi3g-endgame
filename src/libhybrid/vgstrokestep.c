typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIFixed {
    int m, e;
} VGIFixed;

typedef struct VGIRecip {
    int m;
    int r;
    int e;
} VGIRecip;

typedef struct VGIStroker {
    char pad000[0x18];
    int innerLimit;
    char pad01c[0x28 - 0x1c];
    int join;
    char pad02c[0x78 - 0x2c];
    int xx, xy, yx, yy;
    int unk88;
    int flip;
    int shift;
    int round;
    char pad098[0xac - 0x98];
    int miterLimit;
    VGIFixed width;
    char pad0b8[0x1fc - 0xb8];
    int started;
    VGIPair dir;
    VGIPair startNormal;
    VGIPair startLeft;
    VGIPair startRight;
    int count;
    int closed;
    VGIPair point;
    VGIPair normal;
} VGIStroker;

extern VGIRecip vgiRecip(unsigned x);
extern void vgiForwardTarget(VGIStroker *c, VGIPair a, VGIPair b);
extern void vgiStrokeCap(VGIStroker *c, int start, int cap);
extern void vgiStrokeRound(VGIStroker *c, VGIPair m, VGIPair a, VGIPair n, VGIPair b);

static __inline__ VGIPair vgiPairZero(void)
{
    VGIPair r = { 0, 0 };

    return r;
}

static __inline__ VGIRecip vgiRecipZero(void)
{
    VGIRecip r;

    r.m = 0;
    r.r = 0;
    r.e = 0;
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

static __inline__ VGIPair vgiPairMake(int x, int y)
{
    VGIPair r;

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ VGIPair vgiStrokeMap(VGIStroker *c, VGIPair p)
{
    VGIPair r;

    r.x = (c->xx * p.x + c->xy * p.y + c->round) >> c->shift;
    r.y = (c->yx * p.x + c->yy * p.y + c->round) >> c->shift;
    return r;
}

static __inline__ int vgiNonNegative(int x)
{
    return x & ~(x >> 31);
}

static __inline__ int vgiClampShift(int s, int max)
{
    s &= -(s >= 0);
    if (s > max)
        s = max;
    return s;
}

static __inline__ int vgiShift(int v, int e)
{
    v <<= vgiNonNegative(e);
    return v >> vgiNonNegative(-e);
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

void vgiStrokeStep(VGIStroker *c, VGIPair p, VGIFixed n)
{
    VGIRecip k = vgiRecipZero();
    int len;
    VGIPair sum;
    int side;
    int miter;
    int inner;
    int flip;
    VGIPair o = vgiPairZero();
    VGIPair a = vgiPairZero();
    VGIPair b = vgiPairZero();

    if (c->count == 0) {
        c->count = 1;
        c->dir = p;
        if (c->closed == 0) {
            c->started = 0;
            vgiStrokeCap(c, 1, 1);
        } else {
            b = vgiStrokeMap(c, p);
            c->point = p;
            c->normal = c->startNormal;
            c->startLeft = vgiPairAdd(b, c->startNormal);
            c->startRight = vgiPairSub(c->startNormal, b);
        }
    } else {
        sum = vgiPairAdd(c->dir, p);
        len = sum.x * sum.x + sum.y * sum.y;
        flip = c->flip;
        if (c->dir.x * p.y >= c->dir.y * p.x)
            side = flip == 1;
        else
            side = flip == 0;
        miter = 0;
        if (c->join == 0x1800 && len >= c->miterLimit)
            miter = 1;
        inner = 0;
        if (len >= c->innerLimit && n.m > 0)
            inner = 1;
        if (miter | inner)
            k = vgiRecip(len);
        if (inner) {
            int m = len >> 14;
            int w = c->width.m * (n.m >> 14);
            int t = 0x10000 - m;
            int e = n.e + c->width.e;

            if (m > 0x7fff)
                t = (t * m) >> 16;
            else if (m > 0)
                t = vgiShift(t * k.r, k.e);
            inner = (w >> vgiClampShift(e, 31)) > (t >> vgiClampShift(-e, 31));
        }
        if (miter | inner) {
            int h = vgiNonNegative(k.e + 18) >> 1;
            int e = k.e - h - c->shift + 17;
            int x = ((sum.x << h) * k.r) >> 16;
            int y = ((sum.y << h) * k.r) >> 16;

            o.x = c->xx * x + c->xy * y;
            o.y = c->yx * x + c->yy * y;
            o = vgiPairShift(o, e);
        }
        if ((miter == 0) | (inner == 0)) {
            a = vgiStrokeMap(c, c->dir);
            b = vgiStrokeMap(c, p);
        }
        if (side ? miter : inner) {
            VGIPair t = vgiPairAdd(o, c->startNormal);

            vgiForwardTarget(c, c->startLeft, t);
            c->startLeft = t;
        } else {
            VGIPair l = vgiPairAdd(a, c->startNormal);

            vgiForwardTarget(c, c->startLeft, l);
            c->startLeft = vgiPairAdd(b, c->startNormal);
            if (side == 0) {
                vgiForwardTarget(c, l, c->startNormal);
                vgiForwardTarget(c, c->startNormal, c->startLeft);
            } else if (c->join == 0x1801) {
                vgiStrokeRound(c, c->dir, l, p, c->startLeft);
            } else {
                vgiForwardTarget(c, l, c->startLeft);
            }
        }
        if (side ? inner : miter) {
            VGIPair t = vgiPairSub(c->startNormal, o);

            vgiForwardTarget(c, t, c->startRight);
            c->startRight = t;
        } else {
            VGIPair r = vgiPairSub(c->startNormal, a);

            vgiForwardTarget(c, r, c->startRight);
            c->startRight = vgiPairSub(c->startNormal, b);
            if (side != 0) {
                vgiForwardTarget(c, c->startNormal, r);
                vgiForwardTarget(c, c->startRight, c->startNormal);
            } else if (c->join == 0x1801) {
                VGIPair from = vgiPairMake(-c->dir.x, -c->dir.y);
                VGIPair to = vgiPairMake(-p.x, -p.y);

                vgiStrokeRound(c, to, c->startRight, from, r);
            } else {
                vgiForwardTarget(c, c->startRight, r);
            }
        }
        c->dir = p;
    }
}
