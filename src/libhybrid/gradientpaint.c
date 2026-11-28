#include "hg.h"
#include "hgj.h"

extern int hgjArrayLength(HGJArray *a);
extern int *hgjArrayInts(HGJArray *a, int i, int n);
extern float *hgjArrayFloats(HGJArray *a, int i, int n);
extern void hgjArrayRelease(HGJArray *a);

typedef struct A2DGTransform {
    int unk00[14];
    int dirty;
    int changed;
} A2DGTransform;

typedef struct A2DGGradientPaint {
    void *ctx;
    int unk04[3];
    void *props;
    A2DGTransform *transform;
} A2DGGradientPaint;

unsigned A2DG_getMagic(void)
{
    return 0xcafebabe;
}

void A2DG_nop0(void)
{
}

void A2DG_nop1(void)
{
}

void A2DG_nop2(void)
{
}

static float *gradientGetStops(A2DGGradientPaint *p, int n, void *ctx)
{
    float *v;

    if (n > hgPropCount(p->props, 0x1a03)) {
        hgError(ctx, 5, "Requested index doesn't exist");
        return 0;
    }
    v = hgTempAlloc(ctx, n * 4);
    if (v == 0) {
        hgError(ctx, 3, 0);
        return 0;
    }
    hgPropGetv(p->props, 0x1a03, n, v);
    return v;
}

void A2DGGradientPaint_setStopList(A2DGGradientPaint *p, HGJArray *offsets, HGJArray *colors)
{
    void *ctx = p->ctx;
    float *off = 0;
    int *col = 0;
    int k = 0;
    int ok = 1;
    int max = hgGetLimit(0x1164);
    int n, m, i;
    float *buf;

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
        return;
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
    hgPropSetv(p->props, 0x1a03, k, buf);
    hgTempFree(ctx, buf);
}

int A2DGGradientPaint_getNumStops(A2DGGradientPaint *p)
{
    return hgPropCount(p->props, 0x1a03) / 5;
}

void A2DGGradientPaint_adjustStop(A2DGGradientPaint *p, int index, float offset, int color)
{
    void *ctx = p->ctx;
    int n = hgPropCount(p->props, 0x1a03);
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
    hgPropGetv(p->props, 0x1a03, n, buf);
    buf[k++] = offset;
    buf[k++] = hgByteToUnit((color >> 16) & 0xff);
    buf[k++] = hgByteToUnit((color >> 8) & 0xff);
    buf[k++] = hgByteToUnit(color & 0xff);
    buf[k] = hgByteToUnit((color >> 24) & 0xff);
    hgPropSetv(p->props, 0x1a03, n, buf);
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

    if ((unsigned)(method - 0x1c00) > 2) {
        hgError(ctx, 2, "Invalid spread method");
        return;
    }
    hgPropSeti(p->props, 0x1a02, method);
}

int A2DGGradientPaint_getSpreadMethod(A2DGGradientPaint *p)
{
    return hgPropGeti(p->props, 0x1a02);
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
    t->changed = 1;
    t->dirty = 1;
}

A2DGTransform *A2DGGradientPaint_getGradientTransform(A2DGGradientPaint *p)
{
    return p->transform;
}
