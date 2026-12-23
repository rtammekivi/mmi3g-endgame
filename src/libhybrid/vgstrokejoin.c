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
    int cos;
    int sin;
    int limit;
    int steps;
    char pad0a8[0x1a4 - 0xa8];
    int fill;
    char pad1a8[0x200 - 0x1a8];
    VGIPair dir;
    VGIPair startNormal;
    VGIPair startLeft;
    VGIPair startRight;
} VGIStroker;

extern void vgiForwardTarget(VGIStroker *c, VGIPair a, VGIPair b);
extern void vgiStrokeJoinEnd(VGIStroker *c) __asm__("FUN_0003d904");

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

void vgiStrokeJoin(VGIStroker *c, VGIPair n)
{
    VGIPair d;
    VGIPair left;
    VGIPair right;
    int flip;
    int side;
    int s;
    int i;

    if (c->dir.x * n.x + c->dir.y * n.y >= c->limit) {
        c->dir = vgiPairMid(n, c->dir);
        vgiStrokeJoinEnd(c);
        c->dir = n;
        return;
    }
    vgiStrokeJoinEnd(c);
    d = c->dir;
    left = c->startLeft;
    right = c->startRight;
    flip = c->flip;
    if (d.x * n.y >= d.y * n.x)
        side = flip == 1;
    else
        side = flip == 0;
    s = c->sin;
    if (side == 0)
        s = -s;
    for (i = c->steps; i > 0; i--) {
        int x = (d.x * c->cos - s * d.y) >> 14;
        int y = (s * d.x + d.y * c->cos) >> 14;
        VGIPair m = vgiStrokeMap(c, vgiPairMake(x, y));
        VGIPair p = c->startNormal;
        VGIPair l = vgiPairAdd(m, p);
        VGIPair r = vgiPairSub(p, m);

        if ((c->fill != 0) & (side == 0))
            vgiForwardTarget(c, l, left);
        else
            vgiForwardTarget(c, left, l);
        if ((c->fill != 0) & (side != 0))
            vgiForwardTarget(c, right, r);
        else
            vgiForwardTarget(c, r, right);
        d = vgiPairMake(x, y);
        left = l;
        right = r;
        if (x * n.x + y * n.y >= c->limit)
            break;
    }
    if (c->fill != 0) {
        if (side != 0) {
            vgiForwardTarget(c, c->startNormal, c->startRight);
            vgiForwardTarget(c, c->startNormal, c->startRight);
            vgiForwardTarget(c, right, c->startNormal);
            vgiForwardTarget(c, right, c->startNormal);
        } else {
            vgiForwardTarget(c, c->startLeft, c->startNormal);
            vgiForwardTarget(c, c->startLeft, c->startNormal);
            vgiForwardTarget(c, c->startNormal, left);
            vgiForwardTarget(c, c->startNormal, left);
        }
    }
    c->dir = n;
    c->startLeft = left;
    c->startRight = right;
}
