#include "vgi.h"

typedef struct VGIImageRef2 {
    int unk00;
    VGIPaint *obj;
} VGIImageRef2;

extern void vgiImageParamGet(VGIContext *ctx, void *o, int type, int count, void *values, int isFloat)
    __asm__("FUN_00026a14");
extern void vgiPathParamGet(VGIContext *ctx, void *o, int type, int count, void *values, int isFloat)
    __asm__("FUN_00026b08");
extern void vgiPaintParamGet(VGIContext *ctx, void *o, int type, int count, void *values, int isFloat)
    __asm__("FUN_00026ca8");

void vgiParamQuery(VGIContext *ctx, VGHandle object, int type, int count, void *values, int isFloat)
{
    int isImage = vgiIsImage(ctx, object);
    int isPath = vgiIsPath(ctx, object);
    int isPaint = vgiIsPaint(ctx, object);

    if (!(isImage | isPath | isPaint)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        return;
    }
    if (isImage) {
        VGIPaint *p = ((VGIImageRef2 *)object)->obj;
        vgiPaintUsed(ctx, p);
        vgiImageParamGet(ctx, p, type, count, values, isFloat);
    } else if (isPath) {
        VGIPath *pp = vgiPathObject(object);
        vgiPathParamGet(ctx, pp, type, count, values, isFloat);
    } else {
        VGIPaint *p = vgiPaintObject(object);
        vgiPaintUsed(ctx, p);
        vgiPaintParamGet(ctx, p, type, count, values, isFloat);
    }
}
