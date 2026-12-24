#include <float.h>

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

extern float vgiCubicParameter(float *length, const VGIVec *p0, const VGIVec *p1, const VGIVec *p2, const VGIVec *p3,
    float t0, float t1, float tolerance, float limit, int depth);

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

static __inline__ int hgLessEqual(float a, float b)
{
    return a <= b;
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

static __inline__ float hgMul(float a, float b)
{
    return a * b;
}

static __inline__ void vgiVecScale(VGIVec *r, const VGIVec *a, float s)
{
    r->x = hgMul(a->x, s);
    r->y = hgMul(a->y, s);
}

static __inline__ void vgiVecAdd(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
}

static __inline__ int vgiVecIsZero(const VGIVec *v)
{
    return v->x == 0.0f && v->y == 0.0f;
}

static __inline__ void vgiVecLerp(VGIVec *r, const VGIVec *a, const VGIVec *b, float t)
{
    VGIVec s;

    vgiVecScale(r, a, 1.0f - t);
    vgiVecScale(&s, b, t);
    vgiVecAdd(r, r, &s);
}

float vgiCubicPointAlong(VGIVec *point, VGIVec *tangent, float length, const VGIVec *p0, const VGIVec *p1,
    const VGIVec *p2, const VGIVec *p3)
{
    VGIVec d01, d12, d23, d03;
    VGIVec p01, p12, p23, p012, p123;
    float l0, l1, l2, sum, chord, tolerance, t;

    vgiVecSub(&d01, p1, p0);
    vgiVecSub(&d12, p2, p1);
    vgiVecSub(&d23, p3, p2);
    vgiVecSub(&d03, p3, p0);
    l0 = vgiVecLength(&d01);
    l1 = vgiVecLength(&d12);
    l2 = vgiVecLength(&d23);
    sum = l0 + l1 + l2;
    chord = vgiVecLength(&d03);
    tolerance = vgiClean((chord * 0.5f + sum * 0.5f) * 0.001f);
    if (hgLessEqual(tolerance, 0.0f))
        t = 0.0f;
    else
        t = vgiCubicParameter(&length, p0, p1, p2, p3, 0.0f, 1.0f, tolerance, FLT_MAX, 0);
    vgiVecLerp(&p01, p0, p1, t);
    vgiVecLerp(&p12, p1, p2, t);
    vgiVecLerp(&p23, p2, p3, t);
    vgiVecLerp(&p012, &p01, &p12, t);
    vgiVecLerp(&p123, &p12, &p23, t);
    vgiVecLerp(point, &p012, &p123, t);
    vgiVecSub(tangent, &p123, &p012);
    if (vgiVecIsZero(tangent)) {
        vgiVecSub(tangent, &p12, &p01);
        if (vgiVecIsZero(tangent)) {
            vgiVecSub(tangent, &p23, &p12);
            if (vgiVecIsZero(tangent))
                vgiVecSub(tangent, p3, p0);
        }
    }
    return length;
}
