#include "a2dg.h"

void A2DGLinearGradientPaint_setGradientVector(A2DGPaint *p, float x0, float y0, float x1, float y1)
{
    static float v[4];

    v[0] = x0;
    v[1] = y0;
    v[2] = x1;
    v[3] = y1;
    vgSetParameterfv(p->paint, VG_PAINT_LINEAR_GRADIENT, 4, v);
}

void A2DGLinearGradientPaint_getGradientVector(A2DGPaint *p, HGJArray *a)
{
    void *ctx = p->ctx;
    float *v;

    if (a == 0) {
        hgError(ctx, 1, "Null array");
        return;
    }
    if (hgjArrayLength(a) <= 3)
        hgError(ctx, 5, "Array too small");
    v = hgjArrayFloatsRW2(a, 0, 4);
    if (v == 0)
        hgError(ctx, 3, 0);
    vgGetParameterfv(p->paint, VG_PAINT_LINEAR_GRADIENT, 4, v);
    hgjArrayRelease(a);
}
