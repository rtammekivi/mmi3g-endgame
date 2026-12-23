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
    char pad098[0x14c - 0x98];
    VGIPair srcStart;
    int srcFlag;
    VGIPair srcShift;
    VGIPair first;
    char pad168[0x180 - 0x168];
    int firstExp;
    char pad184[0x1b0 - 0x184];
    VGIPair origin;
    char pad1b8[4];
    int flags;
    char pad1c0[4];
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
    VGIPair startNormal;
    VGIPair startLeft;
    VGIPair startRight;
    int count;
    int closed;
    VGIPair point;
    VGIPair normal;
    void *chain;
} VGIStroker;

typedef struct VGIScaledVec {
    VGIPair v;
    int e;
} VGIScaledVec;

extern VGIScaledVec vgiScaleVec(VGIPair v);
extern int vgiInvLength(VGIScaledVec v);
extern void vgiStrokeCurve(VGIStroker *c, VGIPair a, int depth, VGIPair p1, VGIPair p2, VGIPair p3, int l0, int l2) __asm__("FUN_0003b598");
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

void vgiStrokeBegin(VGIStroker *c, VGIPair a, VGIPair p1, VGIPair p2, VGIPair p3)
{
    VGIScaledVec o;
    int l0, l1, l2, l3;

    c->start = c->srcStart;
    c->flag = c->srcFlag;
    c->scale = c->srcShift;
    o = vgiScaleVec(vgiPairShrEach(p1, c->srcShift));
    l0 = vgiInvLength(o);
    o = vgiScaleVec(vgiPairDeltaShrEach(p1, p2, c->srcShift));
    l1 = vgiInvLength(o);
    o = vgiScaleVec(vgiPairDeltaShrEach(p2, p3, c->srcShift));
    l2 = vgiInvLength(o);
    o = vgiScaleVec(vgiPairShrEach(p3, c->srcShift));
    l3 = vgiInvLength(o);
    c->length = (l0 + l1 + l2 + l3) >> 13;
    c->offset = 0;
    c->base = a;
    c->lead = p1;
    vgiStrokeCurve(c, a, 8, p1, p2, p3, l0, l2);
    if ((c->flags & 1) == 0)
        vgiEdgeSet(c, vgiPairAdd(a, p3), vgiPairSub(p3, p2));
}
