typedef struct VGIVec {
    float x, y;
} VGIVec;

typedef union HGFloatBits {
    float f;
    int i;
} HGFloatBits;

typedef struct VGIPath {
    int unk00[9];
    int numSegments;
} VGIPath;

typedef struct VGIStrokeKey {
    VGIPath *path;
    int kind;
    const float *matrix;
    float width;
    int cap;
    int join;
    float miterLimit;
    const float *dashes;
    int dashCount;
    float dashPhase;
    int dashReset;
} VGIStrokeKey;

typedef struct VGIClipKey {
    VGIVec lo;
    VGIVec hi;
    int quality;
} VGIClipKey;

typedef struct VGIStrokeOps {
    int w[3];
} VGIStrokeOps;

typedef struct VGIStroker {
    VGIStrokeOps fillOps;
    VGIStrokeOps strokeOps;
    int unk018;
    int active;
    int curve;
    int cap;
    int join;
    VGIStrokeOps ops;
    int m[6];
    int xShift;
    int yShift;
    int tShift;
    int shift;
    int lo[2];
    int hi[2];
    int fracShift;
    int dropShift;
    int nx[2];
    int ny[2];
    int nShift;
    int flip;
    int roundShift;
    int round;
    int cosStep;
    int sinStep;
    int cosLimit;
    int steps;
    int flat;
    int miter;
    int widthInv;
    int widthShift;
    int dashes[16];
    int dashCount;
    int dashShift;
    int dashStart;
    int dashPhase;
    int dashReset;
    char pad10c[0x1b8 - 0x10c];
    int budget;
    int index;
    int left;
} VGIStroker;

extern int hgFloatSqrt(int x);
extern int hgAcos(int x) __asm__("FUN_00042bbc");
extern int vgiFtoi(int x);
extern int hgBitsToFixed(int x, int shift) __attribute__((const));
extern int vgiFloatToFixed(float v, int frac);
extern int vgiPathFitsRange(VGIPath *o, const float *m, const VGIVec *lo, const VGIVec *hi);
extern int vgiSlotNext(VGIStroker *c);
extern int vgiChecked(VGIStroker *c, int n);

static __inline__ VGIVec vgiVecMake(float x, float y)
{
    VGIVec r;

    r.x = x;
    r.y = y;
    return r;
}

static __inline__ int hgBits(float v)
{
    HGFloatBits u;

    u.f = v;
    return u.i;
}

static __inline__ int hgExponent(float v)
{
    return ((unsigned)hgBits(v) >> 23 & 0xff) - 127;
}

static __inline__ int vgiMax(int a, int b)
{
    if (b < a)
        b = a;
    return b;
}

static __inline__ int vgiMin(int a, int b)
{
    if (b > a)
        b = a;
    return b;
}

static __inline__ int vgiLimit(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

static __inline__ float hgSqrt(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatSqrt(u.i);
    return u.f;
}

static __inline__ float hgAcosf(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgAcos(u.i);
    return u.f;
}

static __inline__ int hgToInt(float v)
{
    return vgiFtoi(hgBits(v));
}

static __inline__ float hgMax(float a, float b)
{
    return a > b ? a : b;
}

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

static __inline__ float hgMulAdd(float a, float b, float c)
{
    return a * b + c;
}

static __inline__ int vgiToFixed(float f, int shift)
{
    return hgBitsToFixed(hgBits(f), shift);
}

static __inline__ float hgDiv(float a, float b)
{
    return a / b;
}

static __inline__ float hgPositive(float v)
{
    return v > 0.0f ? v : 0.0f;
}

static __inline__ float vgiDet(float a, float b, float c, float d)
{
    return a * d - b * c;
}

static __inline__ float hgMin(float a, float b)
{
    return a > b ? b : a;
}

static __inline__ float hgClamp(float v, float lo, float hi)
{
    return lo > v ? lo : v > hi ? hi : v;
}

static __inline__ int hgLessEqual(float a, float b)
{
    return a <= b;
}

static __inline__ float hgSqr(float v)
{
    return v * v;
}

static __inline__ int vgiPositive(int x)
{
    x &= ~(x >> 31);
    return x;
}

int vgiStrokeSetup(VGIStroker *c, const VGIStrokeKey *key, const VGIClipKey *clip)
{
    const float *m = key->matrix;
    VGIVec lo, hi;
    VGIVec offset;
    VGIVec a = vgiVecMake(0.0f, 0.0f);
    VGIVec b = vgiVecMake(0.0f, 0.0f);
    float scale = 0.0f;
    VGIVec len = vgiVecMake(0.0f, 0.0f);
    VGIVec margin = vgiVecMake(0.0f, 0.0f);
    int total = 0;
    int shift = 0;
    float tx, ty;

    if (key->path->numSegments == 0)
        return 0;
    c->active = key->kind == 1;
    c->cap = key->cap;
    c->join = key->join;
    c->ops = c->active ? c->strokeOps : c->fillOps;
    if (clip->quality == 0x1200)
        offset = vgiVecMake(0.498046875f, 0.498046875f);
    else
        offset = vgiVecMake(0.03125f, 0.03125f);
    tx = hgAdd(m[2], offset.x);
    ty = hgAdd(m[5], offset.y);
    c->xShift = 30 - vgiMax(hgExponent(m[0]), hgExponent(m[3]));
    c->yShift = 30 - vgiMax(hgExponent(m[1]), hgExponent(m[4]));
    c->tShift = 28 - vgiMax(hgExponent(tx), hgExponent(ty));
    c->m[0] = vgiFloatToFixed(m[0], c->xShift);
    c->m[1] = vgiFloatToFixed(m[1], c->yShift);
    c->m[2] = vgiFloatToFixed(tx, c->tShift);
    c->m[3] = vgiFloatToFixed(m[3], c->xShift);
    c->m[4] = vgiFloatToFixed(m[4], c->yShift);
    c->m[5] = vgiFloatToFixed(ty, c->tShift);
    if (c->active) {
        float w = key->width * 0.5f;

        if (hgLessEqual(w, 0.0f))
            return 0;
        c->flip = vgiDet(m[0], m[1], m[3], m[4]) < 0.0f;
        if (c->flip)
            w = -w;
        a.x = hgMul(m[0], w);
        a.y = hgMul(m[1], w);
        b.x = hgMul(m[3], w);
        b.y = hgMul(m[4], w);
        scale = hgAdd(hgSqrt(hgAdd(hgSqr(hgAdd(a.x, b.y)), hgSqr(hgSub(a.y, b.x)))), hgSqrt(hgAdd(hgSqr(hgSub(a.x, b.y)), hgSqr(hgAdd(a.y, b.x)))));
        len.x = hgSqrt(hgAdd(hgSqr(a.x), hgSqr(a.y)));
        len.y = hgSqrt(hgAdd(hgSqr(b.x), hgSqr(b.y)));
        len.x = hgMax(hgMul(len.x, 1.01f), 1.0f);
        len.y = hgMax(hgMul(len.y, 1.01f), 1.0f);
        if (c->active) {
            float f = 1.0f;

            if (key->join == 0x1800) {
                f = hgClamp(key->miterLimit, 1.0f, 128.0f);
                c->miter = vgiFloatToFixed(1.0f / (f * f), 30);
            }
            if (key->cap == 0x1702)
                f = hgMax(f, hgSqrt(2.0f));
            margin = vgiVecMake(hgMul(len.x, f), hgMul(len.y, f));
        }
    }
    c->shift = 29 - vgiMax(12, vgiMax(hgExponent(margin.x), hgExponent(margin.y)) + 2);
    lo.x = hgSub(clip->lo.x, margin.x);
    lo.y = hgSub(clip->lo.y, margin.y);
    hi.x = hgAdd(clip->hi.x, margin.x);
    hi.y = hgAdd(clip->hi.y, margin.y);
    if (vgiPathFitsRange(key->path, key->matrix, &lo, &hi) == 0)
        return 0;
    c->lo[0] = vgiFloatToFixed(hgAdd(lo.x, offset.x), c->shift) - 32;
    c->lo[1] = vgiFloatToFixed(hgAdd(lo.y, offset.y), c->shift) - 32;
    c->hi[0] = vgiFloatToFixed(hgAdd(hi.x, offset.x), c->shift) + 32;
    c->hi[1] = vgiFloatToFixed(hgAdd(hi.y, offset.y), c->shift) + 32;
    if (c->active) {
        float inv = 1.0f / hgClamp(scale, 1.0f, 256.0f);
        float cs, sn, lim;
        int step;

        c->nShift = 14 - vgiMax(vgiMax(hgExponent(a.x), hgExponent(a.y)), vgiMax(hgExponent(b.x), hgExponent(b.y)));
        c->fracShift = c->shift - 1;
        c->fracShift = vgiMin(c->fracShift, c->nShift + 14);
        c->fracShift = vgiMin(c->fracShift, 5);
        c->dropShift = vgiMin(c->shift - c->fracShift, 31);
        c->roundShift = vgiMin(c->nShift - c->fracShift + 14, 31);
        c->round = (1 << c->roundShift) >> 1;
        c->nx[0] = vgiFloatToFixed(a.x, c->nShift);
        c->nx[1] = vgiFloatToFixed(a.y, c->nShift);
        c->ny[0] = vgiFloatToFixed(b.x, c->nShift);
        c->ny[1] = vgiFloatToFixed(b.y, c->nShift);
        cs = hgMax(hgMulAdd(-1.28f, inv, 1.0f), 0.5f);
        sn = hgSqrt(hgSub(1.0f, hgSqr(cs)));
        c->cosStep = vgiFloatToFixed(cs, 14);
        step = vgiFloatToFixed(sn, 14);
        c->sinStep = step;
        c->cosLimit = c->cosStep << 14;
        c->steps = hgToInt(hgDiv(3.14159265f, hgAcosf(cs)));
        if (c->flip == 0)
            c->sinStep = -step;
        lim = hgMul(3.9f, inv);
        c->flat = vgiFloatToFixed(hgSqr(hgMin(1.0f, lim)), 14);
        {
            float v = 1.0f / (key->width * key->width);
            int s = 13 - hgExponent(v);

            c->widthInv = vgiFloatToFixed(v, s);
            c->widthShift = s - 30;
        }
    }
    c->curve = 0;
    c->budget = 0x4000;
    c->dashCount = 0;
    c->dashShift = 0x100;
    if (c->active) {
        int e = -127;
        int i;

        c->dashCount = vgiLimit(key->dashCount & ~1, 16);
        for (i = c->dashCount - 1; i >= 0; i--) {
            int x = hgExponent(hgPositive(key->dashes[i]));

            e = vgiMax(e, x);
        }
        c->dashShift = 29 - e;
        for (i = 0; i < c->dashCount; i++) {
            c->dashes[i] = vgiPositive(vgiToFixed(key->dashes[i], c->dashShift));
            total += c->dashes[i] >> shift;
            while (total > 0x1fffffff && shift <= 30) {
                total >>= 1;
                shift++;
            }
        }
        c->curve = total > 0;
    }
    if (c->curve == 0) {
        c->index = 0;
        c->dashReset = 0;
    } else {
        int e = 29 - hgExponent(key->dashPhase);
        int s = vgiMax(c->dashShift - e, shift);
        int left = vgiToFixed(key->dashPhase, c->dashShift - s);
        int n = vgiMin(s - shift, 31);
        int t = total >> n;

        if (t == 0) {
            left = 0;
        } else if (t >= (unsigned)left) {
            left <<= n;
        } else {
            left %= t;
            left <<= n;
            if (left < 0)
                left = vgiPositive(left + total);
        }
        c->index = c->dashCount - 1;
        do {
            left -= vgiSlotNext(c) >> shift;
        } while (vgiChecked(c, left) && c->index < c->dashCount - 1);
        c->dashReset = key->dashReset;
        c->left = vgiMin(left, 0) << shift;
        c->dashStart = c->index;
        c->dashPhase = c->left;
    }
    return 1;
}
