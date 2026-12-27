#include "egl.h"

extern int hgfTargetBind(HGFDisplay *d, HGFTarget *t);

static __inline__ __attribute__((always_inline)) int
hgfMakeCurrentImpl(HGFContext *c, HGFDisplay *d, HGFTarget *t)
{
    if (c == 0 && t == 0) {
        if (d->p->mode == 1)
            eglMakeCurrent(d->dpy, 0, 0, 0);
        return 1;
    }
    if (c == 0 || t == 0)
        return 0;
    if (c != 0) {
        if (d->p->mode == 1) {
            EGLSurface s = t->slots[t->cur].egl;
            EGLint err;

            eglMakeCurrent(d->dpy, s, s, c->handle);
            err = eglGetError();
            if (err != 0x3000) {
                d->p->error = err;
                return 0;
            }
        } else
            gf_context_set_surface(c->handle, t->slots[t->cur].surf);
    }
    t->context = c;
    return 1;
}

int hgfMakeCurrent(HGFDisplay *d, HGFTarget *t, HGFContext *c)
{
    return hgfMakeCurrentImpl(c, d, t);
}

int hgfSwap(HGFDisplay *d, HGFTarget *t)
{
    HGFDisplay *disp = d;
    HGFTarget *tgt = t;
    int r;

    if (disp->p->mode == 1)
        eglWaitGL();
    r = hgfSurfaceSync(tgt->src);
    if (r == 0)
        r = hgfTargetBind(disp, tgt);
    if (r != 0) {
        disp->p->error = r;
        return 0;
    }
    if (tgt->context != 0 && !hgfMakeCurrent(d, t, tgt->context))
        return 0;
    return 1;
}
