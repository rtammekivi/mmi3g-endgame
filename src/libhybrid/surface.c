#include "hwgplatform.h"

extern void hgfTargetDestroy(void *d, void *t);
extern int hgfDisplayWidth(void *d, void *t);
extern int hgfDisplayHeight(void *d, void *t);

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
