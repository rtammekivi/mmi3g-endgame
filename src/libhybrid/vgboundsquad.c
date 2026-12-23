typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIBounds VGIBounds;

extern float vgiQuadAt(float a, float b, float c, float t);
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

static __inline__ float hgNeg(float a)
{
    return -a;
}

static __inline__ float hgDiv(float a, float b)
{
    return a / b;
}

static __inline__ int hgNotEqual(float a, float b)
{
    return a != b;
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

void vgiBoundsQuad(VGIBounds *b, int second, const VGIVec *p0, const VGIVec *p1, const VGIVec *p2)
{
    VGIVec a, t;

    vgiBoundsExtend(b, second, p0);
    vgiBoundsExtend(b, second, p2);
    if (second) {
        vgiBoundsExtend(b, second, p1);
        return;
    }
    vgiVecAdd(&a, p1, p1);
    vgiVecSub(&a, p0, &a);
    vgiVecAdd(&a, &a, p2);
    vgiVecSub(&t, p1, p0);
    if (hgNotEqual(a.x, 0.0f)) {
        t.x = hgDiv(t.x, hgNeg(a.x));
        if (hgGreaterEqual(t.x, 0.0f) && hgLess(t.x, 1.0f))
            vgiBoundsAddX(b, vgiQuadAt(p0->x, p1->x, p2->x, t.x));
    }
    if (hgNotEqual(a.y, 0.0f)) {
        t.y = hgDiv(t.y, hgNeg(a.y));
        if (hgGreaterEqual(t.y, 0.0f) && hgLess(t.y, 1.0f))
            vgiBoundsAddY(b, vgiQuadAt(p0->y, p1->y, p2->y, t.y));
    }
}
