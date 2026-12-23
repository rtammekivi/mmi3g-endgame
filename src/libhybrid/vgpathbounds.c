typedef struct VGIVec3 {
    float x, y, z;
} VGIVec3;

typedef struct VGIMatrix {
    float m[3][3];
} VGIMatrix;

typedef struct VGIPath {
    char pad00[56];
    int boundsValid;
    float minX, minY, maxX, maxY;
    int tightValid;
    float tightMinX, tightMinY, tightMaxX, tightMaxY;
} VGIPath;

extern void vgiPathUpdateBounds(VGIPath *o, int tight) __asm__("FUN_00031e68");
extern void vgiMatrixApply(VGIVec3 *out, const VGIMatrix *m, const VGIVec3 *v);

static __inline__ int hgGreater(float a, float b)
{
    return a > b;
}

static __inline__ float hgMin(float a, float b)
{
    return b > a ? a : b;
}

static __inline__ float hgMax(float a, float b)
{
    return a > b ? a : b;
}

static __inline__ void vgiVec3Set(VGIVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

int vgiPathBounds(VGIPath *o, float *minX, float *minY, float *maxX, float *maxY)
{
    if (o->boundsValid == 0)
        vgiPathUpdateBounds(o, 0);
    if (hgGreater(o->minX, o->maxX) || hgGreater(o->minY, o->maxY)) {
        *minX = 0.0f;
        *minY = 0.0f;
        *maxX = -1.0f;
        *maxY = -1.0f;
    } else {
        *minX = o->minX;
        *minY = o->minY;
        *maxX = o->maxX;
        *maxY = o->maxY;
    }
    return 1;
}

int vgiPathTransformedBounds(VGIPath *o, const VGIMatrix *m, float *minX, float *minY, float *maxX, float *maxY)
{
    VGIVec3 p[4];

    if (o->tightValid == 0)
        vgiPathUpdateBounds(o, 1);
    if (hgGreater(o->tightMinX, o->tightMaxX) || hgGreater(o->tightMinY, o->tightMaxY)) {
        *minX = 0.0f;
        *minY = 0.0f;
        *maxX = -1.0f;
        *maxY = -1.0f;
    } else {
        vgiVec3Set(&p[0], o->tightMinX, o->tightMinY, 1.0f);
        vgiVec3Set(&p[1], o->tightMinX, o->tightMaxY, 1.0f);
        vgiVec3Set(&p[2], o->tightMaxX, o->tightMaxY, 1.0f);
        vgiVec3Set(&p[3], o->tightMaxX, o->tightMinY, 1.0f);
        vgiMatrixApply(&p[0], m, &p[0]);
        vgiMatrixApply(&p[1], m, &p[1]);
        vgiMatrixApply(&p[2], m, &p[2]);
        vgiMatrixApply(&p[3], m, &p[3]);
        *minX = hgMin(hgMin(hgMin(p[0].x, p[1].x), p[2].x), p[3].x);
        *minY = hgMin(hgMin(hgMin(p[0].y, p[1].y), p[2].y), p[3].y);
        *maxX = hgMax(hgMax(hgMax(p[0].x, p[1].x), p[2].x), p[3].x);
        *maxY = hgMax(hgMax(hgMax(p[0].y, p[1].y), p[2].y), p[3].y);
    }
    return 1;
}
