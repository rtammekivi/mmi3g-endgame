#include <string.h>

typedef struct VGIPathObject {
    int unk00[4];
    int datatype;
    int unk14[3];
    const char *segments;
    int unk24[2];
    char *coords;
} VGIPathObject;

typedef union HGFloatBits {
    float f;
    unsigned i;
} HGFloatBits;

extern int vgiPathCoordCount(const char *segs, int n);
extern unsigned hgFloatClean(unsigned x);
extern void vgiPathReset(VGIPathObject *o);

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

int vgiPathModify(VGIPathObject *o, int start, int count, const float *data)
{
    int before = vgiPathCoordCount(o->segments, start);
    int n = vgiPathCoordCount(o->segments + start, count);
    int size;
    char *dst;
    int i;

    if (n == 0)
        return 1;
    size = vgiDatatypeSize(o->datatype);
    dst = o->coords + before * size;
    if (o->datatype == 3) {
        float *d = (float *)dst;
        const float *f = data;

        for (i = 0; i < n; i++)
            *d++ = vgiClean(*f++);
    } else {
        memcpy(dst, data, n * size);
    }
    vgiPathReset(o);
    return 1;
}
