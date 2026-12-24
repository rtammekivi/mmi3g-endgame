#include <string.h>
#include "hgegli.h"

int hgeglBindGL(void *native, HGEGLSurface *draw, HGEGLSurface *read, int on, HGEGLThread *t, HGEGLFuncs *f)
{
    register void *vg __asm__("r13") = native;
    HGEGLSurface *d = draw;
    HGEGLSurface *r = read;
    int o = on;
    HGEGLState *s = t->state;
    int drawFormat[24];
    int readFormat[24];
    int attrs[29];

    if (s == 0 | f == 0)
        return 0;
    memset(drawFormat, 0, 96);
    memset(readFormat, 0, 96);
    hgeglConfigGet(attrs, d->config, s);
    if (d != r) {
        if (!hgeglSurfaceBuffers(d, o, s) || !hgeglSurfaceBuffers(r, o, s)) {
            ((void (*)(void *, int *, int *))f->destroyVG)(vg, drawFormat, readFormat);
            return 0;
        }
    } else if (!hgeglSurfaceBuffers(d, o, s)) {
        ((void (*)(void *, int *, int *))f->destroyVG)(vg, drawFormat, readFormat);
        return 0;
    }
    hgeglSurfaceFormat(drawFormat, d, attrs, s);
    hgeglConfigGet(attrs, r->config, s);
    hgeglSurfaceFormat(readFormat, r, attrs, s);
    ((void (*)(void *, int *, int *))f->destroyVG)(vg, drawFormat, readFormat);
    return 1;
}
