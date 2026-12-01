#include "vgi.h"
#include "hg.h"

VGPaint vgCreatePaint(void)
{
    VGIContext *ctx = vgiGetContext(1);
    void *p;
    VGPaint h;
    if (ctx == 0)
        return 0;
    p = vgiPaintCreate();
    if (p == 0) {
        vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
        return 0;
    }
    vgiLock(1);
    h = vgiRegisterPaint(ctx, p);
    vgiUnlock(1);
    if (h != 0)
        return h;
    vgiPaintDestroy(p);
    vgiSetError(ctx, VG_OUT_OF_MEMORY_ERROR);
    return 0;
}

void vgDestroyPaint(VGPaint paint)
{
    VGIContext *ctx = vgiGetContext(1);
    if (ctx == 0)
        return;
    vgiLock(1);
    if (!vgiIsPaint(ctx, paint)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return;
    }
    vgiReleasePaint(ctx, paint);
    vgiUnlock(1);
}

void vgSetPaint(VGPaint paint, int modes)
{
    VGIContext *ctx = vgiGetContext(1);
    if (ctx == 0)
        return;
    vgiLock(1);
    if (paint != 0 && !vgiIsPaint(ctx, paint)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return;
    }
    if (modes & ~3) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        vgiUnlock(1);
        return;
    }
    vgiClearPaints(ctx, modes);
    if (modes & VG_FILL_PATH) {
        if (paint == 0)
            vgiSetFillPaint(ctx, 0);
        else
            vgiSetFillPaint(ctx, paint);
    }
    if (modes & VG_STROKE_PATH) {
        if (paint == 0)
            vgiSetStrokePaint(ctx, 0);
        else
            vgiSetStrokePaint(ctx, paint);
    }
    vgiUnlock(1);
}

VGPaint vgGetPaint(int mode)
{
    VGIContext *ctx = vgiGetContext(1);
    if (ctx == 0)
        return 0;
    if ((unsigned)(mode - 1) > 1) {
        vgiSetError(ctx, VG_ILLEGAL_ARGUMENT_ERROR);
        return 0;
    }
    if (mode == VG_FILL_PATH)
        return ctx->fillPaint;
    if (ctx->strokePaint != 0)
        return ctx->strokePaint;
    return 0;
}

void vgSetColor(VGPaint paint, unsigned rgba)
{
    VGIContext *ctx = vgiGetContext(1);
    VGIPaint *p;
    if (ctx == 0)
        return;
    vgiLock(1);
    if (!vgiIsPaint(ctx, paint)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return;
    }
    p = vgiPaintObject(paint);
    vgiPaintChanged(ctx, p);
    vgiColorSet(p->color, rgba, &vgiFormats[VGI_FORMAT_RGBA8888]);
    p->r = vgiByteToFloat(rgba >> 24);
    p->g = vgiByteToFloat(rgba >> 16 & 0xff);
    p->b = vgiByteToFloat(rgba >> 8 & 0xff);
    p->a = vgiByteToFloat(rgba & 0xff);
    vgiColorPremultiply(p->color);
    vgiUnlock(1);
}

static __inline__ unsigned short vgiColorComponent(float c)
{
    HGFloat u;
    float x = c * 16384.0f;
    if (x < 0.0f)
        return 0;
    if (x > 16384.0f)
        return 16384;
    u.f = x + 0.5f;
    return vgiFtoi(u.i);
}

static __inline__ void vgiColorQuantize(unsigned short *c, const float *rgba)
{
    float g = rgba[1];
    float b = rgba[2];
    float a = rgba[3];
    c[0] = vgiColorComponent(rgba[0]);
    c[1] = vgiColorComponent(g);
    c[2] = vgiColorComponent(b);
    c[3] = vgiColorComponent(a);
}

unsigned vgGetColor(VGPaint paint)
{
    VGIContext *ctx = vgiGetContext(1);
    VGIPaint *p;
    unsigned short c[4];
    HGFloat u;
    if (ctx == 0)
        return 0;
    vgiLock(1);
    if (!vgiIsPaint(ctx, paint)) {
        vgiSetError(ctx, VG_BAD_HANDLE_ERROR);
        vgiUnlock(1);
        return 0;
    }
    p = vgiPaintObject(paint);
    vgiPaintUsed(ctx, p);
    vgiColorQuantize(c, &p->r);
    u.i = vgiColorPack(c, &vgiFormats[VGI_FORMAT_RGBA8888]);
    vgiUnlock(1);
    return u.i;
}
