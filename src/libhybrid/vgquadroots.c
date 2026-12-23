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

static __inline__ float hgNeg(float a)
{
    return -a;
}

static __inline__ float hgMax(float a, float b)
{
    return a > b ? a : b;
}

static __inline__ int hgGreaterEqual(float a, float b)
{
    return a >= b;
}

static __inline__ float hgSqrt(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatSqrt(u.i);
    return u.f;
}

void vgiQuadRoots(float a, float b, float c, float *r0, float *r1)
{
    float h = hgNeg(hgMul(b, 0.5f));
    float s = hgSqrt(hgMax(hgSub(hgMul(h, h), hgMul(a, c)), 0.0f));
    float q = hgAdd(h, hgGreaterEqual(h, 0.0f) ? s : hgNeg(s));

    *r0 = a == 0.0f ? -1.0f : hgDiv(q, a);
    *r1 = q == 0.0f ? -1.0f : hgDiv(c, q);
}
