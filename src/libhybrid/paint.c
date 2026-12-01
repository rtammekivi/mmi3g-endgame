#include "a2dg.h"

void A2DGPaint_destroy(A2DGPaint *p);

A2DGPaint *A2DGPaint_create(void *ctx, unsigned type)
{
    A2DGPaint *p = hgAllocChecked(ctx, sizeof(A2DGPaint), 0, 0, 0);

    if (p == 0)
        return 0;
    if (!hgObjectCreate(p, 4, 1, (void (*)(void *))A2DGPaint_destroy, ctx)) {
        hgFree(ctx, p);
        return 0;
    }
    p->unk04[1] = 0;
    p->paint = vgCreatePaint();
    if (p->paint == 0) {
        hgObjectAbort(p);
        hgOutOfMemory(ctx);
        return 0;
    }
    p->transform = 0;
    p->type = type;
    switch (type) {
    case 2:
        vgSetParameteri(p->paint, VG_PAINT_TYPE, VG_PAINT_TYPE_LINEAR_GRADIENT);
        break;
    case 3:
        vgSetParameteri(p->paint, VG_PAINT_TYPE, VG_PAINT_TYPE_RADIAL_GRADIENT);
        break;
    case 1:
        vgSetParameteri(p->paint, VG_PAINT_TYPE, VG_PAINT_TYPE_COLOR);
        break;
    }
    return p;
}

void A2DGPaint_destroy(A2DGPaint *p)
{
    if (p->paint != 0)
        vgDestroyPaint(p->paint);
    hgObjectDone(p);
    hgFree(p->ctx, p);
}

int A2DGPaint_getType(A2DGPaint *p)
{
    return p->type;
}
