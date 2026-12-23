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
    char pad088[8];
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

extern void vgiStrokeFlush(VGIStroker *c, int n) __asm__("FUN_0003a090");
extern void vgiChainLine(void *l, VGIPair a, int ea, VGIPair b, int eb);
extern void vgiStrokeCap(VGIStroker *c, int a, int b) __asm__("FUN_0003ca18");
extern void vgiStrokeStep(VGIStroker *c, VGIPair p, VGIPair n) __asm__("FUN_0003ce70");
extern void vgiForwardTarget(VGIStroker *c, VGIPair a, VGIPair b);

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

static __inline__ VGIPair vgiStrokeMap(VGIStroker *c, VGIPair p)
{
    VGIPair r;

    r.x = (c->xx * p.x + c->xy * p.y + c->round) >> c->shift;
    r.y = (c->yx * p.x + c->yy * p.y + c->round) >> c->shift;
    return r;
}

void vgiStrokeEnd(VGIStroker *c)
{
    if (c->active == 0) {
        vgiStrokeFlush(c, 1);
        vgiChainLine(c->chain, c->last, c->lastExp, c->first, c->firstExp);
    } else if (c->count == 0) {
        if (c->started != 0 && c->join != 0x1700) {
            register VGIPair up __asm__("r5") = { 0, 0x4000 };

            c->dir = up;
            c->started = 0;
            vgiStrokeCap(c, 1, 1);
            vgiStrokeCap(c, 0, 1);
        }
    } else if (c->closed == 0) {
        vgiStrokeCap(c, 0, 1);
    } else {
        VGIPair t, n, a, b;

        if (c->started != 0) {
            vgiStrokeStep(c, c->point, vgiPairMake(0, 0));
        } else {
            c->startNormal = c->normal;
            c->dir = c->point;
            c->started = 0;
            vgiStrokeCap(c, 1, 1);
        }
        t = vgiStrokeMap(c, c->point);
        n = c->normal;
        a = vgiPairAdd(t, n);
        b = vgiPairSub(n, t);
        vgiForwardTarget(c, c->startLeft, a);
        vgiForwardTarget(c, b, c->startRight);
    }
}
