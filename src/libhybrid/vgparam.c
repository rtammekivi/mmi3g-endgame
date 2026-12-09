#include "vgi.h"
#include "vg.h"

extern void vgiParamQuery(VGIContext *ctx, VGHandle object, int type, int count, void *values, int isFloat)
    __asm__("FUN_00027054");

static __inline__ int vgiTypeIs(int a, int b)
{
    return a == b;
}

float vgGetParameterf(VGHandle object, int type)
{
    float v;
    VGIContext *ctx = vgiGetContext(1);

    if (ctx == 0)
        return 0.0f;
    if ((vgiTypeIs(type, 0x1a01) | vgiTypeIs(type, 0x1a03)) ||
        (vgiTypeIs(type, 0x1a04) | vgiTypeIs(type, 0x1a05))) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return 0.0f;
    }
    v = 0.0f;
    vgiLock(1);
    vgiParamQuery(ctx, object, type, 1, &v, 1);
    vgiUnlock(1);
    return v;
}

int vgGetParameteri(VGHandle object, int type)
{
    int v;
    VGIContext *ctx = vgiGetContext(1);

    if (ctx == 0)
        return 0;
    if ((vgiTypeIs(type, 0x1a01) | vgiTypeIs(type, 0x1a03)) ||
        (vgiTypeIs(type, 0x1a04) | vgiTypeIs(type, 0x1a05))) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return 0;
    }
    v = 0;
    vgiLock(1);
    vgiParamQuery(ctx, object, type, 1, &v, 0);
    vgiUnlock(1);
    return v;
}

void vgGetParameterfv(VGHandle object, int type, int count, float *values)
{
    VGIContext *ctx = vgiGetContext(1);

    if (ctx == 0)
        return;
    if (((count <= 0) | (values == 0)) || !vgiIsAligned(values, 4)) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    vgiLock(1);
    vgiParamQuery(ctx, object, type, count, values, 1);
    vgiUnlock(1);
}
