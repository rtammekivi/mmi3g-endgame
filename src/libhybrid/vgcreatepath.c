#include "vgi.h"
#include "vg.h"

extern int hgFloatClean(int bits);
extern VGIPath *vgiPathCreate(int format, int datatype, float scale, float bias, int segments, int coords, int caps)
    __asm__("FUN_00031328");

typedef union VGIBits {
    float f;
    int i;
} VGIBits;

static __inline__ float vgiClean(float x)
{
    VGIBits u;
    float f;

    u.f = x;
    u.i = hgFloatClean(u.i);
    f = u.f;
    return f;
}

static __inline__ int vgiAtMost(unsigned a, unsigned b)
{
    return a <= b;
}

VGPath vgCreatePath(int format, int datatype, float scale, float bias, int segments, int coords, int caps)
{
    VGIContext *ctx = vgiGetContext(1);
    register VGIPath *p __asm__("r10");
    float b;
    VGPath h;

    if (ctx == 0)
        return 0;
    if (format != 0) {
        vgiSetError(ctx, VG_UNSUPPORTED_PATH_FORMAT_ERROR);
        return 0;
    }
    if (!vgiAtMost(datatype, 3)) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return 0;
    }
    scale = vgiClean(scale);
    b = vgiClean(bias);
    if (scale == 0.0f) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return 0;
    }
    p = vgiPathCreate(format, datatype, scale, b, segments, coords, caps);
    if (p == 0) {
        vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
        return 0;
    }
    vgiLock(1);
    h = vgiRegisterPath(ctx, p);
    vgiUnlock(1);
    if (h == 0) {
        vgiPathObjectDestroy(p);
        vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
        return 0;
    }
    return h;
}
