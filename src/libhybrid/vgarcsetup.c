typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIMatrix9 {
    float m[9];
} VGIMatrix9;

extern double hgAbs(double x) __asm__("fabs");
extern unsigned hgFloatCleanFinite(unsigned x) __attribute__((const));
extern unsigned hgFloatRsqrt(unsigned x) __attribute__((const));
extern unsigned hgFloatSqrt(unsigned x) __attribute__((const));
extern unsigned hgCos(unsigned x);
extern unsigned hgSin(unsigned x);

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

static __inline__ int hgLessEqual(float a, float b)
{
    return a <= b;
}

static __inline__ int hgNotEqual(float a, float b)
{
    return a != b;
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

static __inline__ void vgiVecSet(VGIVec *r, float x, float y)
{
    r->x = x;
    r->y = y;
}

static __inline__ int vgiVecIsZero(const VGIVec *v)
{
    return v->x == 0.0f && v->y == 0.0f;
}

static __inline__ float hgDot(float ax, float ay, float bx, float by)
{
    return hgAdd(hgMul(ax, bx), hgMul(ay, by));
}

static __inline__ float vgiVecDot(const VGIVec *a, const VGIVec *b)
{
    return hgDot(a->x, a->y, b->x, b->y);
}

static __inline__ void vgiVecScale(VGIVec *r, const VGIVec *a, float s)
{
    r->x = hgMul(a->x, s);
    r->y = hgMul(a->y, s);
}

static __inline__ void vgiVecNormalize(VGIVec *r, const VGIVec *v)
{
    float s = hgClean(vgiVecDot(v, v));

    if (hgNotEqual(s, 0.0f))
        s = hgRsqrt(s);
    vgiVecScale(r, v, s);
}

static __inline__ float hgSqrt(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatSqrt(u.i);
    return u.f;
}

static __inline__ float hgCosine(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgCos(u.i);
    return u.f;
}

static __inline__ float hgSine(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgSin(u.i);
    return u.f;
}

static __inline__ float hgMax(float a, float b)
{
    if (!(a > b))
        a = b;
    return a;
}

static __inline__ float hgAdd3(float a, float b, float c)
{
    return a + b + c;
}

static __inline__ void vgiVecSetX(VGIVec *r, float x)
{
    r->x = x;
}

static __inline__ void vgiVecSetY(VGIVec *r, float y)
{
    r->y = y;
}

static __inline__ void vgiVecPerp(VGIVec *r, const VGIVec *a)
{
    float x = a->y;
    float y = -a->x;

    r->x = x;
    r->y = y;
}

static __inline__ void vgiVecCopy(VGIVec *r, const VGIVec *a)
{
    r->x = a->x;
    r->y = a->y;
}

static __inline__ void vgiVecHalf(VGIVec *r, const VGIVec *a)
{
    vgiVecSet(r, a->x * 0.5f, a->y * 0.5f);
}

static __inline__ int vgiVecEqual(const VGIVec *a, const VGIVec *b)
{
    return a->x == b->x && a->y == b->y;
}

static __inline__ void vgiVecNeg(VGIVec *r, const VGIVec *a)
{
    r->x = -a->x;
    r->y = -a->y;
}

static __inline__ void vgiVecClean(VGIVec *r, const VGIVec *a)
{
    r->x = hgClean(a->x);
    r->y = hgClean(a->y);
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

static __inline__ void vgiMatrixSet(VGIMatrix9 *m, float a, float b, float c, float d, float e, float f, float g, float h, float i)
{
    m->m[0] = a;
    m->m[1] = b;
    m->m[2] = c;
    m->m[3] = d;
    m->m[4] = e;
    m->m[5] = f;
    m->m[6] = g;
    m->m[7] = h;
    m->m[8] = i;
}

static __inline__ void vgiMatrixApply(VGIVec *r, const VGIMatrix9 *m, const VGIVec *a)
{
    float x = a->x;
    float y = a->y;

    r->x = hgClean(hgAdd3(m->m[0] * x, m->m[1] * y, m->m[2]));
    r->y = hgClean(hgAdd3(m->m[3] * x, m->m[4] * y, m->m[5]));
}

int vgiArcSetup(float rx, float ry, float angle, const VGIVec *p0, const VGIVec *end, VGIVec *from, VGIVec *to, VGIMatrix9 *m, int op)
{
    VGIVec h;
    VGIVec u;
    VGIVec v;
    float c;
    float s;
    float d;
    float x;

    if (rx == 0.0f || ry == 0.0f || vgiVecIsZero(end))
        return 0;
    rx = hgAbs(rx);
    ry = hgAbs(ry);
    angle *= 0.017453292f;
    c = hgCosine(angle);
    s = hgSine(angle);
    vgiVecHalf(&h, end);
    vgiVecSetX(&u, hgDot(c, s, h.x, h.y) / rx);
    vgiVecSetY(&u, hgSub(hgMul(h.y, c), hgMul(h.x, s)) / ry);
    d = u.x;
    d *= d;
    d += u.y * u.y;
    if (hgLessEqual(d, 0.0f))
        return 0;
    if (hgLessEqual(d, 1.0f)) {
        vgiVecScale(&v, &u, hgSqrt(hgMax(1.0f / d - 1.0f, 0.0f)));
        vgiVecPerp(&v, &v);
        if (op == 18 | op == 24)
            vgiVecNeg(&v, &v);
        vgiVecAdd(from, &u, &v);
        vgiVecSub(to, &u, &v);
        vgiVecNeg(from, from);
        vgiVecNormalize(from, from);
        vgiVecNormalize(to, to);
    } else {
        float k = hgSqrt(d);

        rx *= k;
        ry *= k;
        vgiVecScale(&u, &u, 1.0f / k);
        vgiVecSet(&v, 0.0f, 0.0f);
        vgiVecNeg(from, &u);
        vgiVecCopy(to, &u);
    }
    vgiVecClean(from, from);
    vgiVecClean(to, to);
    if (vgiVecEqual(from, to) || vgiVecIsZero(from) || vgiVecIsZero(to))
        return 0;
    vgiMatrixSet(m, c * rx, -(s * ry), p0->x + h.x, s * rx, c * ry, p0->y + h.y, 0.0f, 0.0f, 1.0f);
    vgiMatrixApply(&v, m, &v);
    x = v.x;
    m->m[2] = x;
    m->m[5] = v.y;
    m->m[0] = hgClean(m->m[0]);
    m->m[1] = hgClean(m->m[1]);
    m->m[2] = hgClean(x);
    m->m[3] = hgClean(m->m[3]);
    m->m[4] = hgClean(m->m[4]);
    m->m[5] = hgClean(m->m[5]);
    m->m[6] = hgClean(m->m[6]);
    m->m[7] = hgClean(m->m[7]);
    m->m[8] = hgClean(m->m[8]);
    return 1;
}
