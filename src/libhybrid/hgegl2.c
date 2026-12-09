#include "hgegli.h"

void hgeglContextUninit(HGEGLContext *c, HGEGLState *s)
{
    if (c->native != 0) {
        HGEGLFuncs *f = c->kind == 1 ? s->gles1 : s->gles2;

        if (f != 0)
            f->destroy(c->native);
    }
    if (c->vgContext != 0 && s->vg != 0)
        s->vg->destroyVG(c->vgContext);
}

void hgeglContextRemove(HGEGLContext *c, HGEGLState *s)
{
    hgeglContextUnlink(c->display, c);
    hgeglContextUninit(c, s);
    vgiFreeTagged(hgeglTag(), c);
}
