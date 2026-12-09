#include "vgi.h"
#include "vg.h"

extern void vgiParamGet(VGIContext *ctx, int type, int count, void *values, int isFloat) __asm__("FUN_00025aec");

static __inline__ int vgiTypeIs(int a, int b)
{
    return a == b;
}

float vgGetf(int type)
{
    float v;
    VGIContext *ctx = vgiGetContext(1);

    if (ctx == 0)
        return 0.0f;
    if ((vgiTypeIs(type, 0x1106) | vgiTypeIs(type, 0x1114)) ||
        (vgiTypeIs(type, 0x1120) | vgiTypeIs(type, 0x1121))) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return 0.0f;
    }
    v = 0.0f;
    vgiParamGet(ctx, type, 1, &v, 1);
    return v;
}

int vgGeti(int type)
{
    int v;
    VGIContext *ctx = vgiGetContext(1);

    if (ctx == 0)
        return 0;
    if ((vgiTypeIs(type, 0x1106) | vgiTypeIs(type, 0x1114)) ||
        (vgiTypeIs(type, 0x1120) | vgiTypeIs(type, 0x1121))) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return 0;
    }
    v = 0;
    vgiParamGet(ctx, type, 1, &v, 0);
    return v;
}
