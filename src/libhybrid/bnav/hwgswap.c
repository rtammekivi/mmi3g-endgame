#include <stdio.h>
#include "hwgplatform.h"

extern int hgfGetError(void *p);
extern int hgfSwap(void *d, void *t, int *outOfMemory);
extern void HWGContextImpl_setSurface(HWGContextImpl *c, void *s);

void HWGPlatform_swapBuffers(HWGPlatform *p, HWGSurface *s)
{
    void *ctx = p->ctx;
    int outOfMemory = 0;

    if (hgfSwap(s->display->hgf, s->target, &outOfMemory) == 0) {
        char *m = hgAlloc(ctx, 60, 0, 0, 0);

        if (outOfMemory) {
            snprintf(m, 60, "Out of graphics memory at lmgrGetVfb() error %d", hgfGetError(p->gl));
            hgError(ctx, 9, m);
            hgFree(ctx, m);
            return;
        }
        snprintf(m, 60, "Platform error %d", hgfGetError(p->gl));
        hgError(ctx, 6, m);
        hgFree(ctx, m);
        return;
    }
    if (p->surface == s && p->current != 0)
        HWGContextImpl_setSurface(p->current, p->surface);
}
