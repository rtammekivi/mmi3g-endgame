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
    int cos;
    int sin;
    int limit;
    int steps;
    char pad0a8[0x160 - 0xa8];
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

static __inline__ VGIPair vgiPairAdd(VGIPair a, VGIPair b)
{
    VGIPair r;

    r.x = a.x + b.x;
    r.y = a.y + b.y;
    return r;
}

static __inline__ VGIPair vgiStrokeMap(VGIStroker *c, VGIPair p)
{
    VGIPair r;

    r.x = (c->xx * p.x + c->xy * p.y + c->round) >> c->shift;
    r.y = (c->yx * p.x + c->yy * p.y + c->round) >> c->shift;
    return r;
}

static __inline__ VGIPair vgiStrokeRotate(VGIStroker *c, VGIPair v)
{
    VGIPair r;

    r.x = (v.x * c->cos - v.y * c->sin) >> 14;
    r.y = (v.x * c->sin + v.y * c->cos) >> 14;
    return r;
}

void vgiStrokeRound(VGIStroker *c, VGIPair m, VGIPair a, VGIPair n, VGIPair b)
{
    int i;

    for (i = c->steps; i > 0; i--) {
        VGIPair r, q, p;

        if (m.x * n.x + m.y * n.y >= c->limit)
            break;
        r = vgiStrokeRotate(c, m);
        p = c->startNormal;
        q = vgiPairAdd(vgiStrokeMap(c, r), p);
        vgiForwardTarget(c, a, q);
        m = r;
        a = q;
    }
    vgiForwardTarget(c, a, b);
}
