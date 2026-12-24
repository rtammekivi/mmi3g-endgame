typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIStroker {
    char pad000[0x34];
    int widthExp;
    VGIPair row0;
    int tx;
    VGIPair row1;
    int ty;
    VGIPair exp;
    int limit;
    int range;
    int box[4];
    char pad070[0x12c - 0x70];
    VGIPair src[4];
    VGIPair srcExp;
    char pad154[0x160 - 0x154];
    VGIPair pts[4];
    int ptsExp;
    int clip[4];
    VGIPair size;
    int width;
} VGIStroker;

extern int vgiFixedBatch(VGIPair *dst, const VGIPair *src, int count, int bits, int limit);

static __inline__ int vgiMin(int a, int b)
{
    if (b > a)
        b = a;
    return b;
}

#define vgiMulsHigh(hi, a, b) __asm__("dmuls.l %1,%2\n\tsts mach,%0" : "=r" (hi) : "r" (a), "r" (b))

static __inline__ int vgiMulHigh(int a, int b)
{
    int hi;

    vgiMulsHigh(hi, a, b);
    return hi;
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

static __inline__ VGIPair vgiPairOffset(int x, int y, VGIPair t)
{
    VGIPair r;

    r.x = x + t.x;
    r.y = y + t.y;
    return r;
}

void vgiStrokeFlush(VGIStroker *c, int n)
{
    int e, k, x, y, i, left, room;
    VGIPair s, t;

    x = c->srcExp.x + c->exp.x;
    y = c->srcExp.y + c->exp.y;
    e = vgiMin(vgiMin(x, y) - 34, c->limit);
    k = vgiMin(c->limit - e, 31);
    s.x = vgiMin(c->srcExp.x + c->exp.x - e - 32, 31);
    s.y = vgiMin(c->srcExp.y + c->exp.y - e - 32, 31);
    t = vgiPairMake(c->tx >> k, c->ty >> k);
    for (i = n - 1; i >= 0; i--) {
        VGIPair u, w;

        u.x = vgiMulHigh(c->src[i].x, c->row0.x) >> s.x;
        u.y = vgiMulHigh(c->src[i].y, c->row0.y) >> s.y;
        w.x = vgiMulHigh(c->src[i].x, c->row1.x) >> s.x;
        w.y = vgiMulHigh(c->src[i].y, c->row1.y) >> s.y;
        c->pts[i] = vgiPairOffset(u.x + u.y, w.x + w.y, t);
    }
    room = c->range - e;
    left = room - vgiFixedBatch(c->pts, c->pts, n, 29, room);
    c->ptsExp = c->range - left;
    k = vgiMin(left, 31);
    c->clip[0] = c->box[0] >> k;
    c->clip[1] = c->box[1] >> k;
    c->clip[2] = c->box[2] >> k;
    c->clip[3] = c->box[3] >> k;
    c->size = vgiPairSub(*(VGIPair *)&c->clip[2], *(VGIPair *)&c->clip[0]);
    c->width = c->ptsExp + c->ptsExp + c->widthExp;
}
