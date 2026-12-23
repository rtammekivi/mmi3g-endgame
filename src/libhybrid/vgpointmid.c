extern unsigned hgFloatCleanFinite(unsigned x);
extern unsigned hgFloatRsqrt(unsigned x);

typedef struct VGIPoint {
    float x, y;
} VGIPoint;

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;

static __inline__ float hgAdd(float a, float b)
{
    return a + b;
}

static __inline__ float hgMul(float a, float b)
{
    return a * b;
}

static __inline__ float hgNeg(float a)
{
    return -a;
}

static __inline__ float hgClean(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatCleanFinite(u.i);
    return u.f;
}

static __inline__ float hgRsqrt(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatRsqrt(u.i);
    return u.f;
}

static __inline__ float vgiDot(float ax, float ay, float bx, float by)
{
    return hgAdd(hgMul(ax, bx), hgMul(ay, by));
}

static __inline__ float hgAverage(float p, float q)
{
    p = hgMul(p, 0.5f);
    p += hgMul(q, 0.5f);
    return p;
}

static __inline__ int hgNotEqual(float a, float b)
{
    return a != b;
}

static __inline__ void vgiSet(VGIPoint *o, float x, float y)
{
    o->x = x;
    o->y = y;
}

static __inline__ void vgiNegate(VGIPoint *o)
{
    o->x = hgNeg(o->x);
    o->y = hgNeg(o->y);
}

static __inline__ void vgiScale(VGIPoint *o, const VGIPoint *a, float s)
{
    o->x = hgMul(a->x, s);
    o->y = hgMul(a->y, s);
}

static __inline__ void vgiNormalize(VGIPoint *o, const VGIPoint *a)
{
    float l = hgClean(vgiDot(a->x, a->y, a->x, a->y));
    float s = l;

    if (hgNotEqual(l, 0.0f))
        s = hgRsqrt(l);
    vgiScale(o, a, s);
}

void vgiPointMid(VGIPoint *o, const VGIPoint *a, const VGIPoint *b, int flag)
{
    VGIPoint t, u;
    float x, ty, uy;

    x = hgClean(hgAverage(a->x, b->x));
    o->x = x;
    o->y = hgClean(hgAverage(a->y, b->y));
    vgiSet(&t, hgNeg(a->y), ty = a->x);
    if (vgiDot(x, o->y, x, o->y) > 0.25f) {
        if (0.0f > vgiDot(t.x, ty, b->x, b->y)) {
            o->x = hgNeg(x);
            o->y = hgNeg(o->y);
        }
    } else {
        vgiSet(&u, b->y, uy = hgNeg(b->x));
        o->x = hgClean(hgAverage(t.x, u.x));
        o->y = hgClean(hgAverage(t.y, uy));
    }
    if (flag)
        vgiNegate(o);
    vgiNormalize(o, o);
}
