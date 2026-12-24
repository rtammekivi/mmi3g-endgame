typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef struct VGIMatrix9 {
    float m[9];
} VGIMatrix9;

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;

typedef struct VGIPath {
    int unk00[8];
    char *segments;
    int numSegments;
    int unk28[14];
    int built;
} VGIPath;

typedef struct VGILenCache {
    VGIPath *path;
    float *lengths;
    int *starts;
    int unk0c;
    VGIVec *points;
} VGILenCache;

extern const int vgiSegmentCoords[] __asm__("d_00049918") __attribute__((visibility("hidden")));
extern unsigned hgFloatCleanFinite(unsigned x) __attribute__((const));
extern unsigned hgFloatSqrt(unsigned x) __attribute__((const));
extern float vgiArrayGet(VGIPath *p, int i);
extern int vgiPathCacheReserve(VGILenCache *c, const VGIPath *p);
extern float vgiCubicArcLength(const VGIVec *p0, const VGIVec *p1, const VGIVec *p2, const VGIVec *p3);
extern int vgiArcSetup(float rx, float ry, float angle, const VGIVec *p0, const VGIVec *end, VGIVec *from, VGIVec *to, VGIMatrix9 *m, int op);
extern int vgiArcToCubics(VGIVec *out, const VGIVec *p0, const VGIVec *end, const VGIVec *from, const VGIVec *to,
    const VGIMatrix9 *m, int flip);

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

static __inline__ float hgClean(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatCleanFinite(u.i);
    return u.f;
}

static __inline__ float hgSqrt(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatSqrt(hgFloatCleanFinite(u.i));
    return u.f;
}

static __inline__ void vgiVecSet(VGIVec *r, float x, float y)
{
    r->x = x;
    r->y = y;
}

static __inline__ void vgiVecCopy(VGIVec *r, const VGIVec *a)
{
    r->x = a->x;
    r->y = a->y;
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

static __inline__ float vgiVecLength(const VGIVec *v)
{
    return hgSqrt(v->x * v->x + v->y * v->y);
}

static __inline__ void vgiMatrixIdentity(VGIMatrix9 *m)
{
    float one = 1.0f;
    float zero = 0.0f;

    m->m[0] = one;
    m->m[1] = zero;
    m->m[2] = zero;
    m->m[3] = zero;
    m->m[4] = one;
    m->m[5] = zero;
    m->m[6] = zero;
    m->m[7] = zero;
    m->m[8] = one;
}

int vgiPathCacheBuild(VGIPath *p, VGILenCache *c)
{
    VGIMatrix9 m;
    VGIVec pts[16];
    VGIVec start, cur, ctl;
    float total;
    int k, np, i;

    if (p->numSegments == 0) {
        p->built = 1;
        return 1;
    }
    if (!vgiPathCacheReserve(c, p))
        return 0;
    k = 0;
    np = 0;
    total = 0.0f;
    vgiVecSet(&start, 0.0f, 0.0f);
    vgiVecSet(&cur, 0.0f, 0.0f);
    vgiVecSet(&ctl, 0.0f, 0.0f);
    for (i = 0; i < p->numSegments; i++) {
        unsigned char seg;
        int op, rel, n, first;

        first = np;
        seg = p->segments[i];
        op = seg & 30;
        rel = seg & 1;
        n = vgiSegmentCoords[op >> 1];

        switch (op) {
        case 0: {
            VGIVec d;

            vgiVecSub(&d, &start, &cur);
            total = hgAdd(total, vgiVecLength(&d));
            vgiVecCopy(&c->points[np++], &start);
            vgiVecCopy(&ctl, &start);
            vgiVecCopy(&cur, &start);
            break;
        }
        case 2: {
            VGIVec e;

            vgiVecSet(&e, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            if (rel == 1)
                vgiVecAdd(&e, &e, &cur);
            vgiVecCopy(&c->points[np++], &e);
            vgiVecCopy(&start, &e);
            vgiVecCopy(&ctl, &e);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 4: {
            VGIVec e, d;

            vgiVecSet(&e, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            if (rel == 1)
                vgiVecAdd(&e, &e, &cur);
            vgiVecSub(&d, &e, &cur);
            total = hgAdd(total, vgiVecLength(&d));
            vgiVecCopy(&c->points[np++], &e);
            vgiVecCopy(&ctl, &e);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 6: {
            VGIVec e, d;

            vgiVecSet(&e, vgiArrayGet(p, k), cur.y);
            if (rel == 1)
                e.x = hgAdd(e.x, cur.x);
            vgiVecSub(&d, &e, &cur);
            total = hgAdd(total, vgiVecLength(&d));
            vgiVecCopy(&c->points[np++], &e);
            vgiVecCopy(&ctl, &e);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 8: {
            VGIVec e, d;

            vgiVecSet(&e, cur.x, vgiArrayGet(p, k));
            if (rel == 1)
                e.y = hgAdd(e.y, cur.y);
            vgiVecSub(&d, &e, &cur);
            total = hgAdd(total, vgiVecLength(&d));
            vgiVecCopy(&c->points[np++], &e);
            vgiVecCopy(&ctl, &e);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 10: {
            VGIVec q, e, c0, c1;

            vgiVecSet(&q, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            vgiVecSet(&e, vgiArrayGet(p, k + 2), vgiArrayGet(p, k + 3));
            if (rel == 1) {
                vgiVecAdd(&q, &q, &cur);
                vgiVecAdd(&e, &e, &cur);
            }
            vgiVecCopy(&c0, &q);
            vgiVecScale(&c0, &c0, 2.0f);
            vgiVecAdd(&c0, &cur, &c0);
            vgiVecScale(&c0, &c0, 1.0f / 3.0f);
            vgiVecCopy(&c1, &q);
            vgiVecScale(&c1, &c1, 2.0f);
            vgiVecAdd(&c1, &e, &c1);
            vgiVecScale(&c1, &c1, 1.0f / 3.0f);
            total = hgAdd(total, vgiCubicArcLength(&cur, &c0, &c1, &e));
            vgiVecCopy(&c->points[np++], &c0);
            vgiVecCopy(&c->points[np++], &c1);
            vgiVecCopy(&c->points[np++], &e);
            vgiVecCopy(&ctl, &q);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 14: {
            VGIVec q, e, c0, c1;

            vgiVecAdd(&q, &cur, &cur);
            vgiVecSub(&q, &q, &ctl);
            vgiVecSet(&e, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            if (rel == 1)
                vgiVecAdd(&e, &e, &cur);
            vgiVecCopy(&c0, &q);
            vgiVecScale(&c0, &c0, 2.0f);
            vgiVecAdd(&c0, &cur, &c0);
            vgiVecScale(&c0, &c0, 1.0f / 3.0f);
            vgiVecCopy(&c1, &q);
            vgiVecScale(&c1, &c1, 2.0f);
            vgiVecAdd(&c1, &e, &c1);
            vgiVecScale(&c1, &c1, 1.0f / 3.0f);
            total = hgAdd(total, vgiCubicArcLength(&cur, &c0, &c1, &e));
            vgiVecCopy(&c->points[np++], &c0);
            vgiVecCopy(&c->points[np++], &c1);
            vgiVecCopy(&c->points[np++], &e);
            vgiVecCopy(&ctl, &q);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 12: {
            VGIVec c0, c1, e;

            vgiVecSet(&c0, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            vgiVecSet(&c1, vgiArrayGet(p, k + 2), vgiArrayGet(p, k + 3));
            vgiVecSet(&e, vgiArrayGet(p, k + 4), vgiArrayGet(p, k + 5));
            if (rel == 1) {
                vgiVecAdd(&c0, &c0, &cur);
                vgiVecAdd(&c1, &c1, &cur);
                vgiVecAdd(&e, &e, &cur);
            }
            total = hgAdd(total, vgiCubicArcLength(&cur, &c0, &c1, &e));
            vgiVecCopy(&c->points[np++], &c0);
            vgiVecCopy(&c->points[np++], &c1);
            vgiVecCopy(&c->points[np++], &e);
            vgiVecCopy(&ctl, &c1);
            vgiVecCopy(&cur, &e);
            break;
        }
        case 16: {
            VGIVec c0, c1, e;

            vgiVecAdd(&c0, &cur, &cur);
            vgiVecSub(&c0, &c0, &ctl);
            vgiVecSet(&c1, vgiArrayGet(p, k), vgiArrayGet(p, k + 1));
            vgiVecSet(&e, vgiArrayGet(p, k + 2), vgiArrayGet(p, k + 3));
            if (rel == 1) {
                vgiVecAdd(&c1, &c1, &cur);
                vgiVecAdd(&e, &e, &cur);
            }
            total = hgAdd(total, vgiCubicArcLength(&cur, &c0, &c1, &e));
            vgiVecCopy(&c->points[np++], &c0);
            vgiVecCopy(&c->points[np++], &c1);
            vgiVecCopy(&c->points[np++], &e);
            vgiVecCopy(&ctl, &c1);
            vgiVecCopy(&cur, &e);
            break;
        }
        default: {
            float rx = vgiArrayGet(p, k);
            float ry = vgiArrayGet(p, k + 1);
            float angle = vgiArrayGet(p, k + 2);
            VGIVec e, d, from, to;

            vgiVecSet(&e, vgiArrayGet(p, k + 3), vgiArrayGet(p, k + 4));
            if (rel == 1) {
                vgiVecCopy(&d, &e);
                vgiVecAdd(&e, &e, &cur);
            } else {
                vgiVecSub(&d, &e, &cur);
            }
            vgiMatrixIdentity(&m);
            if (!vgiArcSetup(rx, ry, angle, &cur, &d, &from, &to, &m, op)) {
                vgiVecSub(&from, &e, &cur);
                total = hgAdd(total, vgiVecLength(&from));
                vgiVecCopy(&c->points[np++], &e);
            } else {
                int flip = 0;
                int j, count;

                if (op == 20 || op == 24)
                    flip = 1;
                count = vgiArcToCubics(pts, &cur, &d, &from, &to, &m, flip);
                for (j = 0; j < count; j++) {
                    total = hgAdd(total, vgiCubicArcLength(&pts[j * 3], &pts[j * 3 + 1], &pts[j * 3 + 2], &pts[j * 3 + 3]));
                    vgiVecCopy(&c->points[np++], &pts[j * 3 + 1]);
                    vgiVecCopy(&c->points[np++], &pts[j * 3 + 2]);
                    vgiVecCopy(&c->points[np++], &pts[j * 3 + 3]);
                }
            }
            vgiVecCopy(&ctl, &e);
            vgiVecCopy(&cur, &e);
            break;
        }
        }
        c->starts[i] = ((np - first) << 26) | first;
        c->lengths[i] = hgClean(total);
        k += n;
    }
    p->built = 1;
    return 1;
}
