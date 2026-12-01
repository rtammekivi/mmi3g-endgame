#include "a2dg.h"

void A2DGRadialGradientPaint_setCenterPoint(A2DGPaint *p, float x, float y)
{
    static float v[5];

    vgGetParameterfv(p->paint, VG_PAINT_RADIAL_GRADIENT, 5, v);
    v[0] = x;
    v[1] = y;
    vgSetParameterfv(p->paint, VG_PAINT_RADIAL_GRADIENT, 5, v);
}

void A2DGRadialGradientPaint_setFocalPoint(A2DGPaint *p, float x, float y)
{
    static float v[5];

    vgGetParameterfv(p->paint, VG_PAINT_RADIAL_GRADIENT, 5, v);
    v[2] = x;
    v[3] = y;
    vgSetParameterfv(p->paint, VG_PAINT_RADIAL_GRADIENT, 5, v);
}

void A2DGRadialGradientPaint_setRadius(A2DGPaint *p, float r)
{
    static float v[5];

    vgGetParameterfv(p->paint, VG_PAINT_RADIAL_GRADIENT, 5, v);
    v[4] = r;
    vgSetParameterfv(p->paint, VG_PAINT_RADIAL_GRADIENT, 5, v);
}

void A2DGRadialGradientPaint_getRadialParams(A2DGPaint *p, HGJArray *a)
{
    void *ctx = p->ctx;
    float *v = hgjArrayFloatsRW2(a, 0, 5);

    if (v == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    vgGetParameterfv(p->paint, VG_PAINT_RADIAL_GRADIENT, 5, v);
    hgjArrayRelease(a);
}

void A2DGRadialGradientPaint_setRadialParams(A2DGPaint *p, HGJArray *a)
{
    void *ctx = p->ctx;
    float *v = hgjArrayFloats(a, 0, 5);

    if (v == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    vgSetParameterfv(p->paint, VG_PAINT_RADIAL_GRADIENT, 5, v);
    hgjArrayRelease(a);
}
