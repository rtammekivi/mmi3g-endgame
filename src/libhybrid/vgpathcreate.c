#include <string.h>

typedef struct VGIPathObject {
    int unk00[3];
    int format;
    int datatype;
    float scale;
    float bias;
    int caps;
    unsigned char *segments;
    int numSegments;
    int maxSegments;
    void *coords;
    int numCoords;
    int maxCoords;
    int dirty;
    float bounds[4];
    int boundsDirty;
    float tight[4];
    int tightDirty;
    int lengthDirty;
} VGIPathObject;

extern void *vgiAllocTagged(unsigned tag, int size) __asm__("FUN_00024d8c");

static __inline__ int vgiDatatypeSize(int t)
{
    if (t == 0)
        return 1;
    if (t == 1)
        return 2;
    return 4;
}

static __inline__ int vgiCapacity(int n)
{
    int m = 0x10000;

    if (m > n)
        m = n;
    return m;
}

VGIPathObject *vgiPathCreate(int format, int datatype, float scale, float bias, int segments, int coords, int caps)
{
    VGIPathObject *p = vgiAllocTagged(0xdefa110c, 104);

    if (p == 0)
        return 0;
    memset(p, 0, 104);
    p->segments = 0;
    p->numSegments = 0;
    p->maxSegments = 0;
    if (segments > 0) {
        p->segments = vgiAllocTagged(0xdefa110c, vgiCapacity(segments));
        if (p->segments != 0)
            p->maxSegments = vgiCapacity(segments);
    }
    p->coords = 0;
    p->numCoords = 0;
    p->maxCoords = 0;
    if (coords > 0) {
        p->coords = vgiAllocTagged(0xdefa110c, vgiDatatypeSize(datatype) * vgiCapacity(coords));
        if (p->coords != 0)
            p->maxCoords = vgiCapacity(coords);
    }
    p->format = format;
    p->datatype = datatype;
    p->bias = bias;
    p->scale = scale;
    p->caps = caps;
    p->dirty = 1;
    p->bounds[0] = 0.0f;
    p->bounds[1] = 0.0f;
    p->bounds[2] = -1.0f;
    p->bounds[3] = -1.0f;
    p->boundsDirty = 1;
    p->tight[0] = 0.0f;
    p->tight[1] = 0.0f;
    p->tight[2] = -1.0f;
    p->tight[3] = -1.0f;
    p->tightDirty = 1;
    p->lengthDirty = 1;
    return p;
}
