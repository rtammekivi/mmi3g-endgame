#include "vgi.h"
#include "vg.h"

extern void vgiParamGet(VGIContext *ctx, int type, int count, void *values, int isFloat) __asm__("FUN_00025aec");

void vgGetiv(int type, int count, int *values)
{
    VGIContext *ctx = vgiGetContext(1);

    if (ctx == 0)
        return;
    if (count <= 0) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    if (values == 0 || !vgiIsAligned(values, 4)) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    vgiParamGet(ctx, type, count, values, 0);
}

void vgGetfv(int type, int count, float *values)
{
    VGIContext *ctx = vgiGetContext(1);

    if (ctx == 0)
        return;
    if (count <= 0) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    if (values == 0 || !vgiIsAligned(values, 4)) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    vgiParamGet(ctx, type, count, values, 1);
}
