#include "hwgplatform.h"

extern void *hgfDisplayCreate(void *p, int idx);
extern void hgfDisplayDestroy(void *d);

HWGDisplay *HWGDisplay_create(int id, HWGPlatform *p)
{
    void *ctx = p->ctx;
    HWGDisplay *d = hgAllocChecked(ctx, sizeof(HWGDisplay), 0, 0, 0);

    if (d == 0)
        return 0;
    if (!hgObjectCreate(d, 3, 1, (void (*)(void *))HWGDisplay_destroy, ctx)) {
        hgFree(ctx, p);
        return 0;
    }
    p->refs = 0;
    d->platform = p;
    d->hgf = hgfDisplayCreate(p->gl, id);
    if (d->hgf == 0) {
        hgObjectAbort(d);
        hgError(ctx, 6, "Couldn't initialize display");
        return 0;
    }
    if (hgObjectLink(d, p))
        return d;
    hgObjectAbort(d);
    return 0;
}

void HWGDisplay_destroy(HWGDisplay *d)
{
    void *ctx = d->ctx;

    if (d->hgf != 0) {
        hgfDisplayDestroy(d->hgf);
        d->hgf = 0;
    }
    hgObjectDone(d);
    hgFree(ctx, d);
}

HWGImageCodec *hwgPlatformCodec(HWGPlatform *p)
{
    return &p->backend->codec;
}

void *hwgPlatformImageLib(HWGPlatform *p)
{
    return p->imageLib;
}

void *HWGPlatform_getLoadQueue(HWGPlatform *p)
{
    return p->queue;
}
