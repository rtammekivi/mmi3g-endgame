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

extern void vgiCubicTangent(VGIVec *out, const VGIVec *p0, const VGIVec *p1, const VGIVec *p2, const VGIVec *p3, float t);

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

static __inline__ void vgiVecSub(VGIVec *d, const VGIVec *a, const VGIVec *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
}

static __inline__ float vgiHypot(float x, float y)
{
    return vgiSqrt(x * x + y * y);
}

static __inline__ float vgiVecLength(const VGIVec *v)
{
    return vgiHypot(v->x, v->y);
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

static __inline__ int hgLess(float a, float b)
{
    return a < b;
}

static __inline__ float hgMin(float a, float b)
{
    return a < b ? a : b;
}

static __inline__ float hgMax(float a, float b)
{
    return a > b ? a : b;
}

static __inline__ float hgClamp(float x, float lo, float hi)
{
    return x < lo ? lo : x > hi ? hi : x;
}

static __inline__ float hgMul(float a, float b)
{
    return a * b;
}

static __inline__ float hgLerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

float vgiCubicParameter(float *length, const VGIVec *p0, const VGIVec *p1, const VGIVec *p2, const VGIVec *p3,
    float t0, float t1, float tolerance, float limit, int depth)
{
    VGIVec d01, d12, d23, d03;
    VGIVec v0, v1;
    VGIVec p01, p12, p23, p012, p123, mid;
    float l0, l1, l2, sum, chord, excess, t, tm;

    vgiVecSub(&d01, p1, p0);
    vgiVecSub(&d12, p2, p1);
    vgiVecSub(&d23, p3, p2);
    vgiVecSub(&d03, p3, p0);
    l0 = vgiVecLength(&d01);
    l1 = vgiVecLength(&d12);
    l2 = vgiVecLength(&d23);
    sum = hgAdd(hgAdd(l0, l1), l2);
    chord = vgiVecLength(&d03);
    excess = vgiClean(sum - chord);
    if (depth > 20 || hgLessEqual(excess, tolerance) || hgGreater(excess, limit * 0.25f)) {
        sum = chord * 0.5f + sum * 0.5f;
        if (hgLess(*length, sum)) {
            float s0, s1, rem, eps = 0.01f;

            vgiCubicTangent(&v0, p0, p1, p2, p3, t0);
            vgiCubicTangent(&v1, p0, p1, p2, p3, t1);
            s0 = vgiVecLength(&v0) + eps;
            s1 = vgiVecLength(&v1) + eps;
            if (depth > 20 || hgLess(hgMax(s0, s1), hgMul(1.0001f, hgMin(s0, s1)))) {
                rem = *length;
                *length = 0.0f;
                return hgLerp(t0, t1, hgClamp(vgiCleanFinite(rem / sum), 0.0f, 1.0f));
            }
        } else {
            *length -= sum;
            return t1;
        }
    }
    vgiVecMid(&p01, p0, p1);
    vgiVecMid(&p12, p1, p2);
    vgiVecMid(&p23, p2, p3);
    vgiVecMid(&p012, &p01, &p12);
    vgiVecMid(&p123, &p12, &p23);
    vgiVecMid(&mid, &p012, &p123);
    tm = t0 * 0.5f + t1 * 0.5f;
    t = vgiCubicParameter(length, p0, &p01, &p012, &mid, t0, tm, tolerance, excess, depth + 1);
    if (hgGreater(*length, 0.0f))
        t = vgiCubicParameter(length, &mid, &p123, &p23, p3, tm, t1, tolerance, excess, depth + 1);
    return t;
}
