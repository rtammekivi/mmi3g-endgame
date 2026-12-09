#include "vgi.h"
#include "vg.h"

extern void vgiParamSet(VGIContext *ctx, int type, int count, const void *values, int isFloat)
    __asm__("FUN_000253fc");

static __inline__ int vgiTypeIs(int a, int b)
{
    return a == b;
}

void vgSetf(int type, float value)
{
    float v = value;
    VGIContext *ctx = vgiGetContext(1);

    if (ctx == 0)
        return;
    if ((vgiTypeIs(type, 0x1106) | vgiTypeIs(type, 0x1114)) ||
        (vgiTypeIs(type, 0x1120) | vgiTypeIs(type, 0x1121))) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    vgiParamSet(ctx, type, 1, &v, 1);
}

void vgSeti(int type, int value)
{
    int v = value;
    VGIContext *ctx = vgiGetContext(1);

    if (ctx == 0)
        return;
    if ((vgiTypeIs(type, 0x1106) | vgiTypeIs(type, 0x1114)) ||
        (vgiTypeIs(type, 0x1120) | vgiTypeIs(type, 0x1121))) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    vgiParamSet(ctx, type, 1, &v, 0);
}
