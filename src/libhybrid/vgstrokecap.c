typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIStroker {
    char pad000[0x1c];
    int active;
    char pad020[4];
    int join;
    char pad028[0x78 - 0x28];
    int xx, xy, yx, yy;
    int unk88;
    int flip;
    int shift;
    int round;
    char pad098[0x160 - 0x98];
    VGIPair first;
    char pad168[0x180 - 0x168];
    int firstExp;
    char pad184[0x1f0 - 0x184];
    VGIPair last;
    int lastExp;
    int started;
    VGIPair dir;
    VGIPair startNormal;
    VGIPair startLeft;
    VGIPair startRight;
    int count;
    int closed;
    VGIPair point;
    VGIPair normal;
    void *chain;
} VGIStroker;

extern void vgiForwardTarget(VGIStroker *c, VGIPair a, VGIPair b);
extern void vgiStrokeRound(VGIStroker *c, VGIPair m, VGIPair a, VGIPair n, VGIPair b) __asm__("FUN_0003ddc8");

static __inline__ VGIPair vgiPairNeg(VGIPair a)
{
    VGIPair r;

    r.x = -a.x;
    r.y = -a.y;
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

static __inline__ VGIPair vgiStrokeMap(VGIStroker *c, VGIPair p)
{
    VGIPair r;

    r.x = (c->xx * p.x + c->xy * p.y + c->round) >> c->shift;
    r.y = (c->yx * p.x + c->yy * p.y + c->round) >> c->shift;
    return r;
}

void vgiStrokeCap(VGIStroker *c, int start, int cap)
{
    VGIPair p, n, t, l, r;

    if (start == c->started)
        return;
    c->started = start;
    p = c->startNormal;
    n = c->dir;
    if (start == 0)
        n = vgiPairNeg(n);
    if (cap != 0 && c->join == 0x1702) {
        VGIPair q;
        int m = (c->flip == 0) - 1;

        q.x = ~m ^ n.y;
        q.y = m ^ n.x;
        p = vgiPairAdd(vgiStrokeMap(c, q), p);
    }
    {
        VGIPair oldLeft = c->startLeft;
        VGIPair oldRight = c->startRight;

        t = vgiStrokeMap(c, n);
        l = vgiPairAdd(t, p);
        c->startLeft = l;
        r = vgiPairSub(p, t);
        c->startRight = r;
        if (start == 0) {
            vgiForwardTarget(c, l, oldRight);
            vgiForwardTarget(c, oldLeft, c->startRight);
        }
    }
    if (cap == 0 || c->join == 0x1702) {
        vgiForwardTarget(c, c->startRight, c->startLeft);
    } else if (c->join == 0x1701) {
        vgiStrokeRound(c, vgiPairNeg(n), c->startRight, n, c->startLeft);
    } else {
        vgiForwardTarget(c, c->startRight, c->startNormal);
        vgiForwardTarget(c, c->startNormal, c->startLeft);
    }
}
