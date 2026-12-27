#include "egl.h"

static int hgfTargetSelect(HGFDisplay *d, HGFTarget *t, int id, unsigned sid)
{
    HGFSlot *s;
    unsigned best;
    int i, bi, r;

    for (i = 0; i < 3; i++) {
        if (id == t->slots[i].id) {
            t->cur = i;
            t->slots[i].age = hgfTargetAge(t);
            return 0;
        }
    }
    best = -1;
    bi = 0;
    for (i = 0; i < 3; i++) {
        if (t->slots[i].age < best) {
            bi = i;
            best = t->slots[i].age;
        }
    }
    s = &t->slots[bi];
    if (s->id != -1) {
        if (d->p->mode == 1 && s->egl != 0) {
            eglDestroySurface(d->dpy, s->egl);
            s->egl = 0;
        }
        if (s->surf != 0) {
            gf_surface_free(s->surf);
            s->surf = 0;
        }
    }
    r = gf_surface_attach_by_sid(&s->surf, d->p->dev, sid);
    if (r != 0)
        return r;
    if (d->p->mode == 1) {
        s->egl = eglCreatePixmapSurface(d->dpy, d->config, s->surf, 0);
        if (s->egl == 0)
            return eglGetError();
    }
    s->id = id;
    s->age = hgfTargetAge(t);
    t->cur = bi;
    return 0;
}

int hgfTargetBind(HGFDisplay *d, HGFTarget *t)
{
    unsigned info[3];
    int r;

    r = hgfSurfaceInfo(t->src, info);
    if (r != 0)
        return r;
    r = hgfTargetSelect(d, t, info[2], info[0]);
    if (r != 0)
        return r;
    return 0;
}
