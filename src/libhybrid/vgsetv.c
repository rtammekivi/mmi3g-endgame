#include "vgi.h"
#include "vg.h"

extern void vgiParamSet(VGIContext *ctx, int type, int count, const void *values, int isFloat)
    __asm__("FUN_000253fc");

void vgSetiv(int type, int count, const int *values)
{
    VGIContext *ctx = vgiGetContext(1);
    int z;
    int c;

    if (ctx == 0)
        return;
    if (count < 0) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    z = (values == 0);
    c = (count > 0);
    if ((z & c) || (z <= 0 && !vgiIsAligned(values, 4))) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    vgiParamSet(ctx, type, count, values, 0);
}

void vgSetfv(int type, int count, const float *values)
{
    VGIContext *ctx = vgiGetContext(1);
    int z;
    int c;

    if (ctx == 0)
        return;
    if (count < 0) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    z = (values == 0);
    c = (count > 0);
    if ((z & c) || (z <= 0 && !vgiIsAligned(values, 4))) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    vgiParamSet(ctx, type, count, values, 1);
}
