#include "hwg.h"

typedef struct HWGSurface {
    void *ctx;
    int unk04;
    int refs;
    int unk0c;
    HWGDisplay *display;
    void *target;
} HWGSurface;

extern void *hgfTargetCreate(void *d, void *win);
extern void hgfTargetDestroy(void *d, void *t);
extern int hgfDisplayWidth(void *d, void *t);
extern int hgfDisplayHeight(void *d, void *t);

void HWGPlatformSurfaceImpl_destroy(HWGSurface *s);

HWGSurface *HWGPlatformSurfaceImpl_create(HWGDisplay *d, void *win)
{
    void *ctx = d->ctx;
    HWGSurface *s = hgAllocChecked(ctx, sizeof(HWGSurface), 0, 0, 0);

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
    s->target = hgfTargetCreate(d->hgf, win);
    if (s->target != 0)
        return s;
    hgObjectAbort(s);
    hgError(ctx, 6, "Window surface creation failed");
    return 0;
}

void HWGPlatformSurfaceImpl_destroy(HWGSurface *s)
{
    s->display->refs--;
    if (s->target != 0)
        hgfTargetDestroy(s->display->hgf, s->target);
    hgObjectDone(s);
    hgFree(s->ctx, s);
}

int HWGPlatformSurfaceImpl_getWidth(HWGSurface *s)
{
    return hgfDisplayWidth(s->display->hgf, s->target);
}

int HWGPlatformSurfaceImpl_getHeight(HWGSurface *s)
{
    return hgfDisplayHeight(s->display->hgf, s->target);
}
