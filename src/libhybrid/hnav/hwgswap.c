#include <stdio.h>
#include "hwgplatform.h"

extern int hgfGetError(void *p);
extern int hgfSwap(void *d, void *t);
extern void HWGContextImpl_setSurface(HWGContextImpl *c, void *s);

void HWGPlatform_swapBuffers(HWGPlatform *p, HWGSurface *s)
{
    void *ctx = p->ctx;

    if (hgfSwap(s->display->hgf, s->target) == 0) {
        char *m = hgAlloc(ctx, 20, 0, 0, 0);

        snprintf(m, 20, "Platform error %d", hgfGetError(p->gl));
        hgError(ctx, 6, m);
        hgFree(ctx, m);
        return;
    }
    if (p->surface == s && p->current != 0)
        HWGContextImpl_setSurface(p->current, p->surface);
}
