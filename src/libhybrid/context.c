#include "hwg.h"

extern void *hgfGetGL(void *p);
extern void *hgfContextCreate(void *d);
extern void hgfContextDestroy(void *d, void *c);

int HWGContextImpl_checkIsCurrent(HWGContextImpl *c)
{
    HWGContextImpl *cur = hwgPlatformCurrent(c->display->platform);

    if (cur != c) {
        hgError(c->ctx, 4, "Context not current");
        return 0;
    }
    return 1;
}

void HWGContextImpl_destroy(HWGContextImpl *c);

HWGContextImpl *HWGContextImpl_create(HWGDisplay *d)
{
    void *ctx = d->ctx;
    HWGContextImpl *c = hgAllocChecked(ctx, sizeof(HWGContextImpl), 0, 0, 0);

    if (c == 0)
        return 0;
    if (!hgObjectCreate(c, 3, 3, (void (*)(void *))HWGContextImpl_destroy, ctx)) {
        hgFree(ctx, c);
        return 0;
    }
    c->refs = 0;
    d->refs++;
    c->display = d;
    c->gl = 0;
    c->renderer = 0;
    c->clearColor = 0;
    c->last = 0;
    c->gl = hgfContextCreate(d->hgf);
    if (c->gl == 0) {
        hgObjectAbort(c);
        hgError(ctx, 6, "Context creation failed");
        return 0;
    }
    c->funcs = hgfGetGL(hwgPlatformGL(d->platform));
    if (c->funcs == 0) {
        hgError(ctx, 6, "No draw backend implementation available");
        return 0;
    }
    c->pool = hgPoolCreate(c);
    if (c->pool == 0) {
        hgError(ctx, 6, "Texture manager init failed");
        return 0;
    }
    return c;
}

void HWGContextImpl_destroy(HWGContextImpl *c)
{
    void *ctx = c->ctx;

    c->display->refs--;
    if (c->pool != 0)
        hgPoolDestroy(c->pool);
    if (c->renderer != 0)
        c->funcs->destroy(c->renderer);
    if (c->gl != 0)
        hgfContextDestroy(c->display->hgf, c->gl);
    hgObjectDone(c);
    hgFree(ctx, c);
}

void HWGContextImpl_printPoolStats(HWGContextImpl *c)
{
    hgPoolPrintStats(c->pool);
}

void HWGContextImpl_initBitmapPool(HWGContextImpl *c, int a, int b, int d, int e, int f)
{
    if (!hgPoolInit(c->pool, a, b, d, e, f))
        hgError(c->ctx, 6, "Pool initialization failed");
}

void *HWGContextImpl_getPlatformImpl(HWGContextImpl *c)
{
    return hwgPlatformImpl(c->display->platform);
}
