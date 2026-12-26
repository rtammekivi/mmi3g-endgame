#include "hwgplatform.h"

extern int hgfMakeCurrent(void *d, void *t, void *c);
extern HWGContextImpl *HWGContextImpl_create(HWGDisplay *d);
extern void HWGContextImpl_setSurface(HWGContextImpl *c, void *s);
extern HWGSurface *HWGPlatformSurfaceImpl_create(HWGDisplay *d, void *win);

void *hwgPlatformGL(HWGPlatform *p)
{
    return p->gl;
}

HWGContextImpl *hwgPlatformCurrent(HWGPlatform *p)
{
    return p->current;
}

HWGDisplay *HWGPlatform_getDisplay(HWGPlatform *p, unsigned id)
{
    void *ctx = p->ctx;

    if (id > 1) {
        hgError(ctx, 2, "Invalid display ID");
        return 0;
    }
    if (p->displays[id] == 0) {
        HWGDisplay *d = HWGDisplay_create(id, p);

        if (d == 0)
            return 0;
        p->displays[id] = d;
        if (!hgObjectLink(p, d))
            return 0;
    }
    return p->displays[id];
}

HWGContextImpl *HWGPlatform_createContext(HWGPlatform *p, HWGDisplay *d)
{
    return HWGContextImpl_create(d);
}

HWGSurface *HWGPlatform_createWindowSurface(HWGPlatform *p, HWGDisplay *d, void *win)
{
    return HWGPlatformSurfaceImpl_create(d, win);
}

void HWGPlatform_makeCurrent(HWGPlatform *p, HWGContextImpl *c, HWGSurface *s)
{
    void *ctx = p->ctx;

    if (((c != 0) & (s == 0)) || ((c == 0) & (s != 0))) {
        hgError(ctx, 2, "Either both or neither of context and surface must be null");
        return;
    }
    if (((s != 0) & (c != 0)) && s->display != c->display) {
        hgError(ctx, 2, "Context and Surface belong to different displays");
        return;
    }
    if (p->surface != 0)
        p->surface->refs--;
    if (p->current != 0)
        p->current->refs--;
    if ((c == 0) & (s == 0)) {
        if (p->surface != 0)
            hgfMakeCurrent(p->surface->display->hgf, 0, 0);
        p->surface = 0;
        p->current = 0;
        return;
    }
    hgfMakeCurrent(s->display->hgf, s->target, c->gl);
    p->surface = s;
    p->current = c;
    HWGContextImpl_setSurface(c, s);
    c->refs++;
    s->refs++;
}
