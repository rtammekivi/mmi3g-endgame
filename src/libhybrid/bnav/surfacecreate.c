#include "hwgplatform.h"

extern void *hgfTargetCreate(void *d, void *win, int *outOfMemory);

void HWGPlatformSurfaceImpl_destroy(HWGSurface *s);

HWGSurface *HWGPlatformSurfaceImpl_create(HWGDisplay *d, void *win)
{
    void *ctx = d->ctx;
    HWGSurface *s = hgAllocChecked(ctx, sizeof(HWGSurface), 0, 0, 0);
    int outOfMemory = 0;

    if (s == 0)
        return 0;
    if (!hgObjectCreate(s, 3, 2, (void (*)(void *))HWGPlatformSurfaceImpl_destroy, ctx)) {
        hgFree(ctx, s);
        return 0;
    }
    s->refs = 0;
    d->refs++;
    s->display = d;
    s->unk0c = 0;
    s->target = hgfTargetCreate(d->hgf, win, &outOfMemory);
    if (s->target != 0)
        return s;
    hgObjectAbort(s);
    hgError(ctx, 6, "Window surface creation failed");
    return 0;
}
