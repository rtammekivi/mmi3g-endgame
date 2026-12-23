typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;

extern unsigned hgFloatClean(unsigned x);
extern unsigned hgFloatCleanFinite(unsigned x) __attribute__((const));
extern unsigned hgFloatSqrt(unsigned x) __attribute__((const));

static __inline__ float vgiSqrt(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatSqrt(hgFloatCleanFinite(u.i));
    return u.f;
}

static __inline__ float vgiClean(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatClean(u.i);
    return u.f;
}

static __inline__ float vgiCleanFinite(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatCleanFinite(u.i);
    return u.f;
}

static __inline__ int hgLessEqual(float a, float b)
{
    return a <= b;
}

static __inline__ int hgGreater(float a, float b)
{
    return a > b;
}

static __inline__ void vgiVecSet(VGIVec *r, float x, float y)
{
    r->x = x;
    r->y = y;
}

static __inline__ void vgiVecSub(VGIVec *d, const VGIVec *a, const VGIVec *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
}

static __inline__ float vgiVecLength(const VGIVec *v)
{
    return vgiSqrt(v->x * v->x + v->y * v->y);
}

static __inline__ float vgiMid(float a, float b)
{
    return vgiCleanFinite(a * 0.5f + b * 0.5f);
}

static __inline__ float hgAdd(float a, float b)
{
    return a + b;
}

static __inline__ void vgiVecMid(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = vgiMid(a->x, b->x);
    r->y = vgiMid(a->y, b->y);
}

float vgiCubicLength(float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3,
    float tolerance, float limit, int depth)
{
    VGIVec p0, p1, p2, p3, d;
    VGIVec p01, p12, p23, p012, p123, mid;
    float sum, chord, excess;

    vgiVecSet(&p0, x0, y0);
    vgiVecSet(&p1, x1, y1);
    vgiVecSet(&p2, x2, y2);
    vgiVecSet(&p3, x3, y3);
    vgiVecSub(&d, &p0, &p1);
    sum = vgiVecLength(&d);
    vgiVecSub(&d, &p1, &p2);
    sum += vgiVecLength(&d);
    vgiVecSub(&d, &p2, &p3);
    sum += vgiVecLength(&d);
    vgiVecSub(&d, &p0, &p3);
    chord = vgiVecLength(&d);
    excess = vgiClean(sum - chord);
    if (depth > 20 || hgLessEqual(excess, tolerance) || hgGreater(excess, limit * 0.25f))
        return chord * 0.5f + sum * 0.5f;
    vgiVecMid(&p01, &p0, &p1);
    vgiVecMid(&p12, &p1, &p2);
    vgiVecMid(&p23, &p2, &p3);
    vgiVecMid(&p012, &p01, &p12);
    vgiVecMid(&p123, &p12, &p23);
    vgiVecMid(&mid, &p012, &p123);
    return hgAdd(vgiCubicLength(p0.x, p0.y, p01.x, p01.y, p012.x, p012.y, mid.x, mid.y, tolerance, excess, depth + 1),
        vgiCubicLength(mid.x, mid.y, p123.x, p123.y, p23.x, p23.y, p3.x, p3.y, tolerance, excess, depth + 1));
}
