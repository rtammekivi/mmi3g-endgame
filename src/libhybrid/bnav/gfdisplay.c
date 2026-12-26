#include <string.h>
#include "gf.h"

extern int hgfTargetBind(HGFDisplay *d, HGFTarget *t, int *outOfMemory);

HGFDisplay *hgfDisplayCreate(HGFPlatform *p0, int idx0)
{
    int idx = idx0;
    HGFPlatform *p = p0;
    gf_display_info_t info;
    HGFDisplay *d = hgAlloc(p->ctx, sizeof(HGFDisplay), 0, 0, 0);
    int r;

    if (d == 0)
        return 0;
    memset(d, 0, sizeof(HGFDisplay));
    d->p = p;
    r = gf_display_attach(&d->disp, p->dev, idx, &info);
    if (r != 0) {
        p->error = r;
        hgfDisplayDestroy(d);
        return 0;
    }
    d->width = info.xres;
    d->height = info.yres;
    d->format = info.format;
    return d;
}

void hgfDisplayDestroy(HGFDisplay *d)
{
    if (d->disp != 0)
        gf_display_detach(d->disp);
    hgFree(d->p->ctx, d);
}

HGFContext *hgfContextCreate(HGFDisplay *d)
{
    HGFContext *c = hgAlloc(d->p->ctx, sizeof(HGFContext), 0, 0, 0);
    int r;

    if (c == 0)
        return 0;
    c->p = d->p;
    r = gf_context_create((gf_context_t *)&c->handle);
    if (r != 0) {
        c->p->error = r;
        return 0;
    }
    gf_context_init(c->handle);
    return c;
}

void hgfContextDestroy(HGFDisplay *d, HGFContext *c)
{
    gf_context_free(c->handle);
    hgFree(d->p->ctx, c);
}

HGFTarget *hgfTargetCreate(HGFDisplay *d0, void *src, int *outOfMemory)
{
    HGFDisplay *d = d0;
    HGFTarget *t = hgAlloc(d->p->ctx, sizeof(HGFTarget), 0, 0, 0);
    int flags, i, r;

    if (t == 0)
        return 0;
    t->context = 0;
    t->cur = -1;
    t->src = src;
    t->counter = 1;
    flags = 34;
    if (d->p->mode == 1)
        flags = 54;
    r = hgfSurfaceCreate(t->src, d->width, d->height, flags);
    if (r != 0) {
        d->p->error = r;
        hgFree(d->p->ctx, t);
        return 0;
    }
    for (i = 0; i < 3; i++) {
        t->slots[i].surf = 0;
        t->slots[i].egl = 0;
        t->slots[i].age = 0;
        t->slots[i].id = -1;
    }
    r = hgfTargetBind(d, t, outOfMemory);
    if (r == 0)
        return t;
    d->p->error = r;
    hgFree(d->p->ctx, t);
    return 0;
}
