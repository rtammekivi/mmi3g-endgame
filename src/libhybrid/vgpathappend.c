#include <string.h>

typedef struct VGIPathObject {
    int unk00[4];
    int datatype;
    int unk14[3];
    char *segments;
    int numSegments;
    int unk28;
    char *coords;
    int coordBytes;
} VGIPathObject;

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;

extern int vgiPathCoordCount(const char *segs, int n);
extern unsigned hgFloatClean(unsigned x);
extern void vgiPathReset(VGIPathObject *o);
extern void vgiFreeTagged(unsigned tag, void *p) __asm__("FUN_00024db8");
extern void *vgiAllocTagged(unsigned tag, int size) __asm__("FUN_00024d8c");

#define VGI_TAG 0xdefa110c

static __inline__ int vgiDatatypeSize(int t)
{
    if (t == 0)
        return 1;
    if (t == 1)
        return 2;
    return 4;
}

static __inline__ float vgiClean(float v)
{
    HGFloatBits u;

    u.f = v;
    u.i = hgFloatClean(u.i);
    return u.f;
}

int vgiPathAppend(VGIPathObject *o, const char *segs, int count, const float *data)
{
    int n;
    int bytes;
    int numSegs;
    char *newSegs;
    char *newCoords = 0;
    int old = o->numSegments;
    int size;
    int i;

    numSegs = old + count;
    newSegs = vgiAllocTagged(VGI_TAG, numSegs);
    if (newSegs == 0)
        return 0;
    n = vgiPathCoordCount(segs, count);
    size = vgiDatatypeSize(o->datatype);
    bytes = o->coordBytes + n * size;
    if (bytes != 0) {
        newCoords = vgiAllocTagged(VGI_TAG, bytes);
        if (newCoords == 0) {
            vgiFreeTagged(VGI_TAG, newSegs);
            return 0;
        }
    }
    if (o->numSegments != 0)
        memcpy(newSegs, o->segments, o->numSegments);
    memcpy(newSegs + old, segs, count);
    if (bytes != 0) {
        if (o->coordBytes != 0)
            memcpy(newCoords, o->coords, o->coordBytes);
        if (o->datatype == 3) {
            float *d = (float *)(newCoords + o->coordBytes);
            const float *f = data;

            for (i = 0; i < n; i++)
                *d++ = vgiClean(*f++);
        } else {
            memcpy(newCoords + o->coordBytes, data, n * size);
        }
    }
    vgiFreeTagged(VGI_TAG, o->segments);
    o->segments = newSegs;
    o->numSegments = numSegs;
    vgiFreeTagged(VGI_TAG, o->coords);
    o->coords = newCoords;
    o->coordBytes = bytes;
    vgiPathReset(o);
    return 1;
}
