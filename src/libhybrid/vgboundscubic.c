typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIBounds VGIBounds;

extern float vgiCubicAt(float a, float b, float c, float d, float t);
extern void vgiQuadRoots(float a, float b, float c, float *r0, float *r1);
extern void vgiBoundsExtend(VGIBounds *b, int second, const VGIVec *p);
extern void vgiBoundsAddX(VGIBounds *b, float x);
extern void vgiBoundsAddY(VGIBounds *b, float y);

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

static __inline__ int hgGreaterEqual(float a, float b)
{
    return a >= b;
}

static __inline__ int hgLess(float a, float b)
{
    return a < b;
}

static __inline__ void vgiVecAdd(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = hgAdd(a->x, b->x);
    r->y = hgAdd(a->y, b->y);
}

static __inline__ void vgiVecSub(VGIVec *r, const VGIVec *a, const VGIVec *b)
{
    r->x = hgSub(a->x, b->x);
    r->y = hgSub(a->y, b->y);
}

static __inline__ void vgiVecScale(VGIVec *r, const VGIVec *a, float s)
{
    r->x = hgMul(a->x, s);
    r->y = hgMul(a->y, s);
}

static __inline__ void vgiVecCopy(VGIVec *r, const VGIVec *a)
{
    r->x = a->x;
    r->y = a->y;
}

void vgiBoundsCubic(VGIBounds *b, int second, const VGIVec *p0, const VGIVec *p1, const VGIVec *p2, const VGIVec *p3)
{
    VGIVec qa, s, qb, qc, r0, r1;

    vgiBoundsExtend(b, second, p0);
    vgiBoundsExtend(b, second, p3);
    if (second) {
        vgiBoundsExtend(b, second, p0);
        vgiBoundsExtend(b, second, p1);
        vgiBoundsExtend(b, second, p2);
        vgiBoundsExtend(b, second, p3);
        return;
    }
    vgiVecCopy(&qa, p0);
    vgiVecScale(&s, p1, 3.0f);
    vgiVecSub(&qa, &s, &qa);
    vgiVecScale(&s, p2, 3.0f);
    vgiVecSub(&qa, &qa, &s);
    vgiVecAdd(&qa, &qa, p3);
    vgiVecAdd(&qb, p0, p0);
    vgiVecScale(&s, p1, 4.0f);
    vgiVecSub(&qb, &qb, &s);
    vgiVecAdd(&s, p2, p2);
    vgiVecAdd(&qb, &qb, &s);
    vgiVecSub(&qc, p1, p0);
    vgiQuadRoots(qa.x, qb.x, qc.x, &r0.x, &r1.x);
    vgiQuadRoots(qa.y, qb.y, qc.y, &r0.y, &r1.y);
    if (hgGreaterEqual(r0.x, 0.0f) && hgLess(r0.x, 1.0f))
        vgiBoundsAddX(b, vgiCubicAt(p0->x, p1->x, p2->x, p3->x, r0.x));
    if (hgGreaterEqual(r1.x, 0.0f) && hgLess(r1.x, 1.0f))
        vgiBoundsAddX(b, vgiCubicAt(p0->x, p1->x, p2->x, p3->x, r1.x));
    if (hgGreaterEqual(r0.y, 0.0f) && hgLess(r0.y, 1.0f))
        vgiBoundsAddY(b, vgiCubicAt(p0->y, p1->y, p2->y, p3->y, r0.y));
    if (hgGreaterEqual(r1.y, 0.0f) && hgLess(r1.y, 1.0f))
        vgiBoundsAddY(b, vgiCubicAt(p0->y, p1->y, p2->y, p3->y, r1.y));
}
