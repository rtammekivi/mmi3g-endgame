typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIMatrix9 {
    float m[9];
} VGIMatrix9;

extern unsigned hgFloatCleanFinite(unsigned x) __attribute__((const));
extern unsigned hgFloatRsqrt(unsigned x) __attribute__((const));
extern unsigned hgFloatSqrt(unsigned x) __attribute__((const));
extern void vgiPointBisect(VGIVec *out, const VGIVec *a, const VGIVec *b, float limit, int flag);
extern void vgiPointMid(VGIVec *o, const VGIVec *a, const VGIVec *b, int flag);

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;
static __inline__ float hgAdd(float a, float b)
{
    return a + b;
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

static __inline__ float hgAdd3(float a, float b, float c)
{
    return a + b + c;
}

static __inline__ void vgiVecCopy(VGIVec *r, const VGIVec *a)
{
    r->x = a->x;
    r->y = a->y;
}

static __inline__ int hgEqual(float a, float b)
{
    return a == b;
}

static __inline__ int vgiVecEqual(const VGIVec *a, const VGIVec *b)
{
    return hgEqual(a->x, b->x) && hgEqual(a->y, b->y);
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

static __inline__ void vgiMatrixApply(VGIVec *r, const VGIMatrix9 *m, const VGIVec *a)
{
    float x = a->x;
    float y = a->y;

    r->x = hgClean(hgAdd3(m->m[0] * x, m->m[1] * y, m->m[2]));
    r->y = hgClean(hgAdd3(m->m[3] * x, m->m[4] * y, m->m[5]));
}

static __inline__ void vgiMatrixRotate(VGIMatrix9 *m, float c, float s)
{
    float ns = -s;
    float zero = 0.0f;
    float one = 1.0f;

    m->m[0] = c;
    m->m[1] = s;
    s = ns;
    m->m[2] = zero;
    m->m[3] = s;
    m->m[4] = c;
    m->m[5] = zero;
    m->m[6] = zero;
    m->m[7] = zero;
    m->m[8] = one;
}

static __inline__ void vgiMatrixUnrotate(VGIMatrix9 *m, float c, float s)
{
    float ns = -s;
    float zero = 0.0f;
    float one = 1.0f;

    m->m[0] = c;
    m->m[1] = ns;
    ns = zero;
    m->m[2] = ns;
    m->m[3] = s;
    m->m[4] = c;
    m->m[5] = zero;
    m->m[6] = zero;
    m->m[7] = zero;
    m->m[8] = one;
}

static __inline__ void vgiMatrixTurn(VGIVec *r, const VGIMatrix9 *m, const VGIVec *a)
{
    float x = a->x;
    float y = a->y;

    r->x = hgClean(hgAdd(m->m[0] * x, m->m[1] * y));
    r->y = hgClean(hgAdd(m->m[3] * x, m->m[4] * y));
}

int vgiArcToCubics(VGIVec *out, const VGIVec *p0, const VGIVec *end, const VGIVec *from, const VGIVec *to,
    const VGIMatrix9 *m, int flip)
{
    VGIMatrix9 back;
    VGIMatrix9 turn;
    VGIVec p;
    VGIVec a;
    VGIVec b;
    VGIVec mid;
    VGIVec d;
    VGIVec c1;
    VGIVec c2;
    VGIVec next;
    int i;
    int n = 0;

    vgiVecCopy(&p, p0);
    vgiVecCopy(&a, from);
    vgiVecCopy(&out[0], p0);
    for (i = 0; i <= 4; i++) {
        vgiPointBisect(&b, from, to, (float)(i + 1) / 5.0f, flip);
        vgiPointMid(&mid, &a, &b, flip);
        vgiMatrixRotate(&turn, mid.x, mid.y);
        vgiMatrixTurn(&d, &turn, &a);
        {
            float k = 1.3333333730697632f;

            k -= 0.3333333432674408f * d.x;
            c1.x = k;
        }
        if (hgNotEqual(d.y, 0.0f))
            {
                float three = 3.0f;

                c1.y = (three - 4.0f * d.x + d.x * d.x) / (d.y * three);
            }
        else
            c1.y = 0.0f;
        c2.x = c1.x;
        c2.y = -c1.y;
        vgiMatrixUnrotate(&back, mid.x, mid.y);
        vgiMatrixTurn(&c1, &back, &c1);
        vgiMatrixApply(&c1, m, &c1);
        vgiMatrixTurn(&c2, &back, &c2);
        vgiMatrixApply(&c2, m, &c2);
        vgiVecClean(&c1, &c1);
        vgiVecClean(&c2, &c2);
        if (i <= 3) {
            vgiMatrixApply(&next, m, &b);
            next.x = hgClean(next.x);
            next.y = hgClean(next.y);
        } else {
            vgiVecAdd(&next, p0, end);
        }
        vgiVecCopy(&out[n * 3 + 1], &c1);
        vgiVecCopy(&out[n * 3 + 2], &c2);
        vgiVecCopy(&out[n * 3 + 3], &next);
        vgiVecCopy(&p, &next);
        vgiVecCopy(&a, &b);
        if (!(vgiVecEqual(&p, &c1) && vgiVecEqual(&p, &c2) && vgiVecEqual(&p, &next)))
            n++;
    }
    return n;
}
