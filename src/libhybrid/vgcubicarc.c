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
extern float vgiCubicLength(float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3,
    float tolerance, float limit, int depth) __asm__("FUN_00030bb4");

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

static __inline__ void vgiVecSub(VGIVec *d, const VGIVec *a, const VGIVec *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
}

static __inline__ float vgiVecLength(const VGIVec *v)
{
    return vgiSqrt(v->x * v->x + v->y * v->y);
}

float vgiCubicArcLength(const VGIVec *p0, const VGIVec *p1, const VGIVec *p2, const VGIVec *p3)
{
    VGIVec d;
    VGIVec *v = &d;
    float x0, x1, x2, x3;
    float sum, chord;

    x0 = p0->x;
    x1 = p1->x;
    v->x = x0 - x1;
    v->y = p0->y - p1->y;
    sum = vgiVecLength(v);
    x2 = p2->x;
    v->x = x1 - x2;
    v->y = p1->y - p2->y;
    sum += vgiVecLength(v);
    x3 = p3->x;
    v->x = x2 - x3;
    v->y = p2->y - p3->y;
    sum += vgiVecLength(v);
    v->x = x0 - x3;
    v->y = p0->y - p3->y;
    chord = vgiVecLength(v);
    return vgiCubicLength(x0, p0->y, x1, p1->y, x2, p2->y, x3, p3->y,
        vgiClean((chord * 0.5f + sum * 0.5f) * 0.001f), FLT_MAX, 0);
}
