#include "vgi.h"
#include "vg.h"

extern void vgiParamStore(VGIContext *ctx, VGHandle object, int type, int count, const void *values, int isFloat)
    __asm__("FUN_00027188");

void vgSetParameteri(VGHandle object, int type, int value)
{
    int v = value;
    VGIContext *ctx = vgiGetContext(1);

    if (ctx != 0) {
        vgiLock(1);
        vgiParamStore(ctx, object, type, 1, &v, 0);
        vgiUnlock(1);
    }
}

void vgSetParameterfv(VGHandle object, int type, int count, const float *values)
{
    VGIContext *ctx = vgiGetContext(1);

    if (ctx != 0) {
        vgiLock(1);
        vgiParamStore(ctx, object, type, count, values, 1);
        vgiUnlock(1);
    }
}
