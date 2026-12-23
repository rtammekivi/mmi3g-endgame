#include "vgi.h"
#include "vg.h"

int vgGetParameterVectorSize(VGHandle object, int type)
{
    VGIContext *ctx = vgiGetContext(1);
    int r;
    int isImage, isPath, isPaint;

    if (ctx == 0)
        return 0;
    r = 0;
    vgiLock(1);
    isImage = vgiIsImage(ctx, object);
    isPath = vgiIsPath(ctx, object);
    isPaint = vgiIsPaint(ctx, object);
    if (!(isImage | isPath | isPaint)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return 0;
    }
    if (isImage) {
        switch (type) {
        case 0x1e00:
        case 0x1e01:
        case 0x1e02:
            r = 1;
            break;
        default:
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
    } else if (isPath) {
        switch (type) {
        case 0x1600:
        case 0x1601:
        case 0x1602:
        case 0x1603:
        case 0x1604:
        case 0x1605:
            r = 1;
            break;
        default:
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
    } else {
        switch (type) {
        case 0x1a00:
        case 0x1a02:
        case 0x1a06:
        case 0x1a07:
            r = 1;
            break;
        case 0x1a01:
        case 0x1a04:
            r = 4;
            break;
        case 0x1a03:
            r = vgiPaintObject(object)->numStops * 5;
            break;
        case 0x1a05:
            r = 5;
            break;
        default:
            vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
            break;
        }
    }
    vgiUnlock(1);
    return r;
}
