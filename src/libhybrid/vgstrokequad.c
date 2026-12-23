typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIStroker {
    char pad000[0x1c];
    int active;
    int curve;
    int join;
    char pad028[0x78 - 0x28];
    int xx, xy, yx, yy;
    int unk88;
    int flip;
    int shift;
    int round;
    char pad098[0x12c - 0x98];
    VGIPair prev;
    VGIPair cur;
    VGIPair ctl0;
    VGIPair ctl1;
    VGIPair srcStart;
    int srcFlag;
    VGIPair srcShift;
    VGIPair first;
    char pad168[0x180 - 0x168];
    int firstExp;
    char pad184[0x1a8 - 0x184];
    VGIPair turn;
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

typedef struct VGIStrokeOut {
    int unk00[13];
    VGIPair origin;
} VGIStrokeOut;

typedef struct VGIStrokeIn {
    int unk00[9];
    VGIPair p[3];
} VGIStrokeIn;

typedef struct VGIScaledVec {
    VGIPair v;
    int e;
} VGIScaledVec;

extern VGIScaledVec vgiScaleVec(VGIPair v);
extern VGIPair vgiNormalize(VGIPair v);
extern void vgiStrokeDegenerate(VGIStroker *c) __asm__("FUN_0003a598");
extern void vgiStrokeStep(VGIStroker *c, VGIPair p, VGIPair n) __asm__("FUN_0003ce70");
extern void vgiStrokeBegin(VGIStroker *c, VGIPair a, VGIPair p1, VGIPair p2, VGIPair p3);
extern void vgiStrokeFlush(VGIStroker *c, int n) __asm__("FUN_0003a090");
extern void vgiQuadWalk(VGIStroker *c, VGIPair o, int depth, VGIPair a, VGIPair b) __asm__("FUN_0003c3ec");
extern void vgiStrokeJoin(VGIStroker *c, VGIPair n) __asm__("FUN_0003d550");
extern void vgiStrokeJoinEnd(VGIStroker *c) __asm__("FUN_0003d904");

static __inline__ VGIPair vgiPairSub(VGIPair a, VGIPair b)
{
    VGIPair r;

    r.x = a.x - b.x;
    r.y = a.y - b.y;
    return r;
}

static __inline__ VGIPair vgiPairZero(void)
{
    VGIPair r;

    r.x = 0;
    r.y = 0;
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

static __inline__ VGIPair vgiScaledVecPair(const VGIScaledVec *o)
{
    VGIPair r;

    r.x = o->v.x;
    r.y = o->v.y;
    return r;
}

#define vgiMulsHigh(hi, a, b) __asm__("dmuls.l %1,%2\n\tsts mach,%0" : "=r" (hi) : "r" (a), "r" (b))

static __inline__ VGIPair vgiPairTwoThirds(VGIPair v, int k)
{
    VGIPair r;
    int x = v.x + v.x;
    int y;

    vgiMulsHigh(x, x, k);
    y = v.y + v.y;
    vgiMulsHigh(y, y, k);

    r.x = x;
    r.y = y;
    return r;
}

void vgiStrokeQuad(VGIStroker *c)
{
    VGIScaledVec o;
    VGIPair d = vgiPairSub(c->cur, c->prev);
    VGIPair v = vgiPairSub(c->ctl0, c->cur);

    if ((d.x == 0 && d.y == 0) || (v.x == 0 && v.y == 0)) {
        c->cur = c->ctl0;
        vgiStrokeDegenerate(c);
        return;
    }
    if (c->started != 0) {
        o = vgiScaleVec(vgiPairTurnShrEach(d, c->srcShift));
        vgiStrokeStep(c, vgiNormalize(vgiScaledVecPair(&o)), vgiPairZero());
    }
    if (c->curve != 0) {
        int k = 0x55555555;
        VGIPair e = vgiPairSub(c->ctl0, c->prev);
        VGIPair t1 = vgiPairTwoThirds(d, k);
        VGIPair t2 = vgiPairTwoThirds(v, k);

        vgiStrokeBegin(c, c->prev, t1, vgiPairSub(e, t2), e);
    } else {
        VGIStrokeOut *out;
        VGIStrokeIn *in;
        VGIPair p;

        vgiStrokeFlush(c, 3);
        out = (VGIStrokeOut *)((char *)c + 380);
        in = (VGIStrokeIn *)((char *)c + 316);
        p = in->p[0];
        out->origin = p;
        vgiQuadWalk(c, p, 8, vgiPairSub(in->p[1], p), vgiPairSub(in->p[2], p));
    }
    if (c->started != 0) {
        o = vgiScaleVec(vgiPairTurnShrEach(v, c->srcShift));
        vgiStrokeJoin(c, vgiNormalize(vgiScaledVecPair(&o)));
        vgiStrokeJoinEnd(c);
        c->turn = vgiPairZero();
    }
}
