static __inline__ float hgAdd(float a, float b)
{
    return a + b;
}

static __inline__ float hgMul(float a, float b)
{
    return a * b;
}

typedef struct VGIVec {
    float x, y;
} VGIVec;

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

void vgiCubicTangent(VGIVec *out, const VGIVec *p0, const VGIVec *p1, const VGIVec *p2, const VGIVec *p3, float t)
{
    VGIVec tmp;
    float tt = hgMul(t, t);
    float s, k0, k1, k2, three;

    s = tt + 1.0f;
    k0 = t + t;
    k0 -= s;
    vgiVecScale(out, p0, k0);
    three = 3.0f;
    s = t * -4.0f;
    s += 1.0f;
    k1 = tt * three;
    k1 += s;
    vgiVecScale(&tmp, p1, k1);
    vgiVecAdd(out, out, &tmp);
    s = tt * three;
    k2 = t + t;
    k2 -= s;
    vgiVecScale(&tmp, p2, k2);
    vgiVecAdd(out, out, &tmp);
    vgiVecScale(&tmp, p3, tt);
    vgiVecAdd(out, out, &tmp);
}
