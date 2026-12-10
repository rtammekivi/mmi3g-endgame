#include "vgi.h"
#include "vg.h"

extern void vgiPaintParamSet(VGIContext *ctx, VGIPaint *p, int type, int count, const void *values, int isFloat)
    __asm__("FUN_00026410");

static __inline__ int vgiTypeIs(int a, int b)
{
    return a == b;
}

void vgiParamStore(VGIContext *ctx, VGHandle object, int type, int count, const void *values, int isFloat)
{
    int isImage = vgiIsImage(ctx, object);
    int isPath = vgiIsPath(ctx, object);
    int isPaint = vgiIsPaint(ctx, object);
    int z;
    int c;

    if (!(isImage | isPath | isPaint)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        return;
    }
    if (count == 1) {
        if ((vgiTypeIs(type, 0x1a01) | vgiTypeIs(type, 0x1a03)) ||
            (vgiTypeIs(type, 0x1a04) | vgiTypeIs(type, 0x1a05))) {
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            return;
        }
    }
    if (count < 0)
        goto bad;
    z = values == 0;
    c = count > 0;
    if ((z & c) || (z <= 0 && !vgiIsAligned(values, 4))) {
bad:
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return;
    }
    if (isPaint) {
        VGIPaint *p = vgiPaintObject(object);
        vgiPaintChanged(ctx, p);
        vgiPaintParamSet(ctx, p, type, count, values, isFloat);
    }
}
