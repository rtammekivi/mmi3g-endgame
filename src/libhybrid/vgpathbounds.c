typedef struct VGIPath {
    char pad00[56];
    int boundsValid;
    float minX, minY, maxX, maxY;
} VGIPath;

extern void vgiPathUpdateBounds(VGIPath *o, int transformed) __asm__("FUN_00031e68");

static __inline__ int hgGreater(float a, float b)
{
    return a > b;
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
