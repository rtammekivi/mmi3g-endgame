#include "a2dg.h"

typedef A2DGPaint A2DGGradientPaint;

void *hgNullMutexCreate(void)
{
    return (void *)0xcafebabe;
}

void hgNullMutexDestroy(void *m)
{
}

void hgNullMutexLock(void *m)
{
}

void hgNullMutexUnlock(void *m)
{
}

static float *gradientGetStops(A2DGGradientPaint *p, int n, void *ctx)
{
    float *v;

    if (n > vgGetParameterVectorSize(p->paint, VG_PAINT_COLOR_RAMP_STOPS)) {
        hgError(ctx, 5, "Requested index doesn't exist");
        return 0;
    }
    v = hgTempAlloc(ctx, n * 4);
    if (v == 0) {
        hgError(ctx, 3, 0);
        return 0;
    }
    vgGetParameterfv(p->paint, VG_PAINT_COLOR_RAMP_STOPS, n, v);
    return v;
}

void A2DGGradientPaint_setStopList(A2DGGradientPaint *p, HGJArray *offsets, HGJArray *colors)
{
    void *ctx = p->ctx;
    register int k __asm__("r9");
    int ok;
    register int max __asm__("r8");
    register int n __asm__("r11");
    int m, i;
    float *off;
    int *col;
    register float *buf __asm__("r10");

    off = 0;
    col = 0;
    k = 0;
    ok = 1;
    max = vgGeti(VG_MAX_COLOR_RAMP_STOPS);
    if ((offsets == 0) | (colors == 0)) {
        hgError(ctx, 1, 0);
        return;
    }
    n = hgjArrayLength(offsets);
    m = hgjArrayLength(colors);
    if (((n != m) | (n < 2)) || n > max) {
        hgError(ctx, 2, "Invalid array size");
        return;
    }
    buf = hgTempAlloc(ctx, n * 20);
    ok &= -(buf != 0);
    if (ok) {
        off = hgjArrayFloats(offsets, 0, n);
        ok &= -(off != 0);
    }
    if (ok) {
        __asm__ ("" : : "r" (ok), "r" (ok));
        col = hgjArrayInts(colors, 0, m);
        ok &= -(col != 0);
    }
    if (!ok) {
        if (buf != 0)
            hgTempFree(ctx, buf);
        if (off != 0)
            hgjArrayRelease(offsets);
        if (col != 0)
            hgjArrayRelease(colors);
        hgError(ctx, 3, 0);
    }
    for (i = 0; i < n; i++) {
        buf[k++] = off[i];
        buf[k++] = hgByteToUnit((col[i] >> 16) & 0xff);
        buf[k++] = hgByteToUnit((col[i] >> 8) & 0xff);
        buf[k++] = hgByteToUnit(col[i] & 0xff);
        buf[k++] = hgByteToUnit((col[i] >> 24) & 0xff);
    }
    hgjArrayRelease(offsets);
    hgjArrayRelease(colors);
    vgSetParameterfv(p->paint, VG_PAINT_COLOR_RAMP_STOPS, k, buf);
    hgTempFree(ctx, buf);
}

int A2DGGradientPaint_getNumStops(A2DGGradientPaint *p)
{
    return vgGetParameterVectorSize(p->paint, VG_PAINT_COLOR_RAMP_STOPS) / 5;
}

void A2DGGradientPaint_adjustStop(A2DGGradientPaint *p, int index, float offset, int color)
{
    void *ctx = p->ctx;
    int n = vgGetParameterVectorSize(p->paint, VG_PAINT_COLOR_RAMP_STOPS);
    int k = index * 5;
    float *buf;

    if (k >= n) {
        hgError(ctx, 5, "Requested index doesn't exist");
        return;
    }
    buf = hgTempAlloc(ctx, n * 4);
    if (buf == 0) {
        hgError(ctx, 3, 0);
        return;
    }
    vgGetParameterfv(p->paint, VG_PAINT_COLOR_RAMP_STOPS, n, buf);
    buf[k++] = offset;
    buf[k++] = hgByteToUnit((color >> 16) & 0xff);
    buf[k++] = hgByteToUnit((color >> 8) & 0xff);
    buf[k++] = hgByteToUnit(color & 0xff);
    buf[k] = hgByteToUnit((color >> 24) & 0xff);
    vgSetParameterfv(p->paint, VG_PAINT_COLOR_RAMP_STOPS, n, buf);
    hgTempFree(ctx, buf);
}

float A2DGGradientPaint_getStopOffset(A2DGGradientPaint *p, int index)
{
    void *ctx = p->ctx;
    int k = index * 5;
    float *v = gradientGetStops(p, k + 1, ctx);
    float r;

    if (v == 0)
        return 0.0f;
    r = v[k];
    hgTempFree(ctx, v);
    return r;
}

int A2DGGradientPaint_getStopColor(A2DGGradientPaint *p, int index)
{
    void *ctx = p->ctx;
    int k = index * 5;
    float *v = gradientGetStops(p, k + 5, ctx);
    unsigned c;

    if (v == 0)
        return 0;
    k++;
    c = (unsigned)(v[k] * 255.0f) << 24;
    c |= ((unsigned)(v[k + 1] * 255.0f) & 0xff) << 16;
    c |= ((unsigned)(v[k + 2] * 255.0f) & 0xff) << 8;
    c |= (unsigned)(v[k + 3] * 255.0f) & 0xff;
    hgTempFree(ctx, v);
    return c;
}

void A2DGGradientPaint_setSpreadMethod(A2DGGradientPaint *p, int method)
{
    void *ctx = p->ctx;

    if ((unsigned)(method - VG_COLOR_RAMP_SPREAD_PAD) > 2) {
        hgError(ctx, 2, "Invalid spread method");
        return;
    }
    vgSetParameteri(p->paint, VG_PAINT_COLOR_RAMP_SPREAD_MODE, method);
}

int A2DGGradientPaint_getSpreadMethod(A2DGGradientPaint *p)
{
    return vgGetParameteri(p->paint, VG_PAINT_COLOR_RAMP_SPREAD_MODE);
}

void A2DGGradientPaint_setGradientTransform(A2DGGradientPaint *p, A2DGTransform *t)
{
    if (t == 0) {
        hgError(p->ctx, 1, "Null transform");
        return;
    }
    if (p->transform != 0)
        hgUnref(p, p->transform);
    hgRef(p, t);
    p->transform = t;
    t->fillDirty = 1;
    t->strokeDirty = 1;
}

A2DGTransform *A2DGGradientPaint_getGradientTransform(A2DGGradientPaint *p)
{
    return p->transform;
}
