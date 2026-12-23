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
    char pad184[0x1b0 - 0x184];
    VGIPair origin;
    char pad1b8[0x1f0 - 0x1b8];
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
extern VGIPair vgiNormalize(VGIPair v);
extern void vgiStrokeMove(VGIStroker *c, VGIPair a, VGIPair s, VGIPair b) __asm__("FUN_0003c8a0");
extern void vgiStrokeJoin(VGIStroker *c, VGIPair n) __asm__("FUN_0003d550");
extern void vgiStrokeSegment(VGIStroker *c, VGIPair a, VGIPair s, VGIPair b) __asm__("FUN_0003ccf0");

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

static __inline__ VGIPair vgiPairShr(VGIPair v, int s)
{
    VGIPair r;

    r.x = v.x >> s;
    r.y = v.y >> s;
    return r;
}

static __inline__ VGIPair vgiScaledVecPair(const VGIScaledVec *o)
{
    VGIPair r;

    r.x = o->v.x;
    r.y = o->v.y;
    return r;
}

void vgiStrokeLine(VGIStroker *c, VGIPair a, VGIPair b)
{
    VGIPair s = vgiPairAdd(a, b);
    VGIPair q, d, v;
    VGIScaledVec o;
    unsigned bits;
    int n, k;

    if (c->active == 0) {
        vgiStrokeMove(c, a, s, b);
        return;
    }
    d = vgiPairSub(s, c->origin);
    v = d;
    bits = ((v.x >> 31) ^ v.x) | ((v.y >> 31) ^ v.y);
    if ((int)bits <= 31)
        return;
    hgLeadingZeros(bits, n);
    k = 18 - n;
    k &= ~(k >> 31);
    v = vgiPairShr(v, k);
    q.x = c->yx * v.x - c->xx * v.y;
    q.y = c->yy * v.x - c->xy * v.y;
    o = vgiScaleVec(q);
    q = vgiNormalize(vgiScaledVecPair(&o));
    c->origin = s;
    if (c->started != 0)
        vgiStrokeJoin(c, q);
    c->dir = q;
    vgiStrokeSegment(c, a, s, b);
}
