#include "gf.h"

extern int hgfTargetBind(HGFDisplay *d, HGFTarget *t, int *outOfMemory);

int hgfMakeCurrent(HGFDisplay *d, HGFTarget *t, HGFContext *c)
{
    HGFContext *ctx = c;
    HGFTarget *tgt = t;

    if (ctx == 0 && tgt == 0)
        return 1;
    if (ctx == 0 || t == 0)
        return 0;
    if (ctx != 0)
        gf_context_set_surface(ctx->handle, tgt->slots[tgt->cur].surf);
    tgt->context = ctx;
    return 1;
}

int hgfSwap(HGFDisplay *d, HGFTarget *t, int *outOfMemory)
{
    HGFDisplay *disp = d;
    HGFTarget *tgt = t;
    int r;

    r = hgfSurfaceSync(t->src);
    if (r == 0)
        r = hgfTargetBind(d, t, outOfMemory);
    if (r != 0) {
        d->p->error = r;
        return 0;
    }
    if (tgt->context != 0 && !hgfMakeCurrent(disp, t, tgt->context))
        return 0;
    return 1;
}
