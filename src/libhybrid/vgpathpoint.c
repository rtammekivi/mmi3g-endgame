typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;

typedef struct VGILenCache {
    void *path;
    float *lengths;
    int *starts;
    int unk0c;
    VGIVec *points;
} VGILenCache;

typedef struct VGIPath {
    int unk00[8];
    unsigned char *segments;
    int unk24[15];
    int built;
} VGIPath;

extern unsigned hgFloatCleanFinite(unsigned x) __attribute__((const));
extern unsigned hgFloatRsqrt(unsigned x) __attribute__((const));
extern int vgiPathCacheBuild(VGIPath *p, VGILenCache *c) __asm__("FUN_00032de0");
extern float vgiLineAdvance(VGIVec *out, VGIVec *dir, float dist, const VGIVec *a, const VGIVec *b);
extern float vgiCubicPointAlong(VGIVec *point, VGIVec *tangent, float length, const VGIVec *p0, const VGIVec *p1,
    const VGIVec *p2, const VGIVec *p3);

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

static __inline__ int hgClz(unsigned x)
{
    int n = 0;

    if (x <= 0xffff) n += 16; else x >>= 16;
    if (x <= 0xff) n += 8; else x >>= 8;
    if (x <= 0xf) n += 4; else x >>= 4;
    if (x <= 3) n += 2; else x >>= 2;
    n += 2 >> x;
    return n;
}

int vgiPointAlongPath(VGIPath *p, VGILenCache *cache, int start, int n, float distance, VGIVec *point, VGIVec *tangent)
{
    const VGIVec *pts, *prev;
    float base, end, target, left;
    int last, i, j, k, step, entry, count;

    for (;;) {
        last = start + n - 1;
        if ((p->segments[last] & 0x1e) != 2)
            break;
        if (--n == 0) {
            vgiVecSet(point, 0.0f, 0.0f);
            vgiVecSet(tangent, 1.0f, 0.0f);
            return 1;
        }
    }
    if (p->built == 0 || cache->path != p) {
        if (!vgiPathCacheBuild(p, cache))
            return 0;
    }
    base = start ? cache->lengths[start - 1] : 0.0f;
    end = cache->lengths[last];
    target = distance > 0.0f ? distance : 0.0f;
    target += base;
    if (n == 1 || hgLessEqual(end, base)) {
        i = last - 1;
    } else {
        step = 1 << (31 - hgClz(n - 1));
        i = start - 1;
        if (hgLessEqual(end, target)) {
            for (; step > 0; step >>= 1) {
                j = i + step;
                if (j < last && cache->lengths[j] < end)
                    i = j;
            }
        } else {
            for (; step > 0; step >>= 1) {
                j = i + step;
                if (j < last && hgLessEqual(cache->lengths[j], target))
                    i = j;
            }
        }
    }
    if (i >= 0)
        left = hgSub(target, cache->lengths[i]);
    else
        left = target;
    i++;
    {
        VGIVec zero = { 0.0f, 0.0f };

        entry = cache->starts[i];
        pts = &cache->points[entry & 0x3ffffff];
        count = entry >> 26;
        prev = (p->segments[i] & 0x1e) == 2 ? pts : i == 0 ? &zero : pts - 1;
        if (count == 1) {
            vgiLineAdvance(point, tangent, left, prev, pts);
        } else {
            for (k = 0; k < count; k += 3) {
                const VGIVec *q = &pts[k];

                left = vgiCubicPointAlong(point, tangent, left, prev, q, q + 1, q + 2);
                if (hgLessEqual(left, 0.0f))
                    break;
                prev = q + 2;
            }
        }
    }
    if (vgiVecIsZero(tangent))
        vgiVecSet(tangent, 1.0f, 0.0f);
    else
        vgiVecNormalize(tangent, tangent);
    return 1;
}
