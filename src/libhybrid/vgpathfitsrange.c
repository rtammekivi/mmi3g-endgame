typedef struct VGIPath VGIPath;
typedef struct VGIMatrix VGIMatrix;

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;

extern unsigned hgFloor(unsigned x);
extern int vgiPathTransformedBounds(VGIPath *o, const VGIMatrix *m, float *minX, float *minY, float *maxX, float *maxY);

static __inline__ int hgGreater(float a, float b)
{
    return a > b;
}

static __inline__ int hgLess(float a, float b)
{
    return a < b;
}

static __inline__ float hgFloorF(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloor(u.i);
    return u.f;
}

static __inline__ float hgCeilF(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloor(u.i ^ 0x80000000) ^ 0x80000000;
    return u.f;
}

int vgiPathFitsRange(VGIPath *o, const VGIMatrix *m, const float *lo, const float *hi)
{
    float b[4];

    if (!vgiPathTransformedBounds(o, m, &b[0], &b[1], &b[2], &b[3]))
        return 0;
    if (hgGreater(hgCeilF(b[0]), hi[0]) || hgGreater(hgCeilF(b[1]), hi[1]) || hgLess(hgFloorF(b[2]), lo[0]) ||
        hgLess(hgFloorF(b[3]), lo[1]))
        return 0;
    return 1;
}
