#include <string.h>
#include "hgegli.h"

extern int hgeglSurfaceVGMatch(HGEGLSurface *sf, int on, HGEGLState *s) __asm__("FUN_0002396c");

int hgeglBindVG(void *vg, HGEGLSurface *sf, int on, HGEGLThread *t)
{
    HGEGLState *s = t->state;
    int buf[53];

    if (s == 0 || s->vg == 0)
        return 0;
    memset(buf, 0, 96);
    hgeglConfigGet(buf + 24, sf->config, s);
    if (!hgeglSurfaceVGMatch(sf, on, s)) {
        ((int (*)(void *, int *))s->vg->unk10)(vg, buf);
        return 0;
    }
    hgeglSurfaceFormat(buf, sf, buf + 24, s);
    if (!((int (*)(void *, int *))s->vg->unk10)(vg, buf))
        return 0;
    if (sf->type == 1 && sf->vgImage != 0)
        return ((int (*)(void *, void *))s->vg->unk18[0])(vg, sf->vgImage);
    return 1;
}
