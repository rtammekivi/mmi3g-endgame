typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIMatrix9 {
    float m[9];
} VGIMatrix9;

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;

typedef struct VGIStroker {
    char pad000[0x20];
    int curve;
    char pad024[0x10c - 0x24];
    VGIVec points[4];
    VGIPair prev;
    VGIPair cur;
    VGIPair ctl0;
    VGIPair ctl1;
    char pad14c[0x1a8 - 0x14c];
    VGIPair turn;
    char pad1b0[0x1fc - 0x1b0];
    int started;
} VGIStroker;

extern int vgiArcSetup(float rx, float ry, float angle, const VGIVec *p0, const VGIVec *args, VGIVec *from, VGIVec *to, VGIMatrix9 *m, int op) __asm__("FUN_0002d9f4");
extern int vgiArcToCubics(VGIVec *out, const VGIVec *p0, const VGIVec *args, const VGIVec *from, const VGIVec *to,
    const VGIMatrix9 *m, int flip) __asm__("FUN_0002e01c");
extern int vgiFloatToFixed(float v, int frac);
extern VGIPair vgiNormalize(VGIPair v);
extern void vgiStrokeLevels(VGIStroker *c, int n);
extern void vgiStrokeDegenerate(VGIStroker *c);
extern void vgiStrokeStep(VGIStroker *c, VGIPair p, VGIPair n);
extern void vgiStrokeBegin(VGIStroker *c, VGIPair a, VGIPair p1, VGIPair p2, VGIPair p3);
extern void vgiEdgeFinish(VGIStroker *c);
extern void vgiStrokeJoin(VGIStroker *c, VGIPair n);
extern void vgiStrokeJoinEnd(VGIStroker *c);

static __inline__ VGIPair vgiPairSub(VGIPair a, VGIPair b)
{
    VGIPair r;

    r.x = a.x - b.x;
    r.y = a.y - b.y;
    return r;
}

static __inline__ VGIPair vgiPairNeg(VGIPair v)
{
    VGIPair r;

    r.x = -v.x;
    r.y = -v.y;
    return r;
}

static __inline__ VGIPair vgiPairZero(void)
{
    VGIPair r;

    r.x = 0;
    r.y = 0;
    return r;
}

static __inline__ unsigned hgBits(float v)
{
    HGFloatBits u;

    u.f = v;
    return u.i;
}

static __inline__ int hgExponent(float v)
{
    return (hgBits(v) >> 23 & 0xff) - 127;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b < a)
        b = a;
    return b;
}

static __inline__ void vgiVecCopy(VGIVec *r, const VGIVec *a)
{
    r->x = a->x;
    r->y = a->y;
}

static __inline__ void vgiVecAdd(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
}

static __inline__ VGIVec vgiMatrixNormal(const VGIMatrix9 *m, const VGIVec *v)
{
    VGIVec r;
    float x = v->x;
    float y = v->y;
    float yx = m->m[3];
    float yy = m->m[4];
    float nx = x * yy;
    float sx = y * yx;
    float ny = m->m[0];
    float sy = m->m[1];

    ny *= y;
    sy *= x;
    nx -= sx;
    ny -= sy;
    r.x = nx;
    r.y = ny;
    return r;
}

static __inline__ VGIPair vgiVecFixed(VGIVec v)
{
    VGIPair r;
    int s = 13 - vgiMax(hgExponent(v.x), hgExponent(v.y));
    int x = vgiFloatToFixed(v.x, s);
    int y = vgiFloatToFixed(v.y, s);

    r.x = x;
    r.y = y;
    return r;
}

void vgiStrokeArc(VGIStroker *c, VGIVec p0, int op, VGIVec end, float rx, float ry, float angle)
{
    VGIMatrix9 m;
    VGIVec pts[16];
    VGIVec from;
    VGIVec to;
    VGIPair n;
    int count;
    int flip = op == 18 | op == 22;
    int i;
    int j;
    int k;

    if (!vgiArcSetup(rx, ry, angle, &p0, &end, &from, &to, &m, op)) {
        vgiVecCopy(&c->points[0], &p0);
        vgiVecAdd(&c->points[1], &p0, &end);
        vgiStrokeLevels(c, 2);
        vgiStrokeDegenerate(c);
        return;
    }
    k = vgiArcToCubics(pts, &p0, &end, &from, &to, &m, !flip);
    if (k == 0)
        return;
    count = k * 3 + 1;
    if (c->started != 0) {
        n = vgiNormalize(vgiVecFixed(vgiMatrixNormal(&m, &from)));
        if (flip)
            n = vgiPairNeg(n);
        vgiStrokeStep(c, n, vgiPairZero());
    }
    for (i = 0; i < count - 1; i += 3) {
        for (j = 0; j <= 3; j++)
            c->points[j] = pts[i + j];
        vgiStrokeLevels(c, 4);
        if (c->curve != 0)
            vgiStrokeBegin(c, c->prev, vgiPairSub(c->cur, c->prev), vgiPairSub(c->ctl0, c->prev), vgiPairSub(c->ctl1, c->prev));
        else
            vgiEdgeFinish(c);
    }
    if (c->started != 0) {
        n = vgiNormalize(vgiVecFixed(vgiMatrixNormal(&m, &to)));
        if (flip)
            n = vgiPairNeg(n);
        vgiStrokeJoin(c, n);
        vgiStrokeJoinEnd(c);
        c->turn = vgiPairZero();
    }
}
