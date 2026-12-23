extern unsigned hgFloatCleanFinite(unsigned x);
extern unsigned hgFloatSqrt(unsigned x);

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;

static __inline__ float hgAdd(float a, float b)
{
    return a + b;
}

static __inline__ float hgSub(float a, float b)
{
    return a - b;
}

static __inline__ float hgMul(float a, float b)
{
    return a * b;
}

static __inline__ float hgDiv(float a, float b)
{
    return a / b;
}

static __inline__ float hgSqrt(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatSqrt(hgFloatCleanFinite(u.i));
    return u.f;
}

static __inline__ int hgLessEqual(float a, float b)
{
    return a <= b;
}

typedef struct VGIVec {
    float x, y;
} VGIVec;

static __inline__ void vgiVecSub(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = hgSub(a->x, b->x);
    r->y = hgSub(a->y, b->y);
}

static __inline__ float vgiVecDot(const VGIVec *a, const VGIVec *b)
{
    return hgAdd(hgMul(a->x, b->x), hgMul(a->y, b->y));
}

static __inline__ void vgiVecScale(VGIVec *r, const VGIVec *a, float s)
{
    r->x = hgMul(a->x, s);
    r->y = hgMul(a->y, s);
}

static __inline__ void vgiVecAdd(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = hgAdd(a->x, b->x);
    r->y = hgAdd(a->y, b->y);
}

float vgiLineAdvance(VGIVec *out, VGIVec *dir, float dist, const VGIVec *a, const VGIVec *b)
{
    VGIVec tmp;
    float len, t;

    vgiVecSub(dir, b, a);
    len = hgSqrt(vgiVecDot(dir, dir));
    if (hgLessEqual(len, dist)) {
        out->x = b->x;
        out->y = b->y;
        return hgSub(dist, len);
    }
    t = hgDiv(dist, len);
    vgiVecScale(out, a, hgSub(1.0f, t));
    vgiVecScale(&tmp, b, t);
    vgiVecAdd(out, out, &tmp);
    return 0.0f;
}
