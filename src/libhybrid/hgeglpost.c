#include "hgegli.h"

int hgeglSurfacePost(HGEGLSurface *sf, int swap, HGEGLThread *t)
{
    int ok;
    HGEGLFuncs *f;

    if (t == 0 || t->state == 0)
        return 0;
    ok = 1;
    f = 0;
    if (t->context2 != 0) {
        if (t->context2->kind == 1)
            f = t->state->gles1;
        else if (t->context2->kind == 2)
            f = t->state->gles2;
    }
    if (sf == t->draw) {
        ok &= hgeglBindGL(t->context2->native, sf, t->read2, swap, t, f);
    } else if (sf == t->read2 && sf != t->draw) {
        ok &= hgeglBindGL(t->context2->native, t->draw, sf, swap, t, f);
    }
    if (sf == t->read)
        ok &= hgeglBindVG(t->context->vgContext, sf, swap, t);
    return ok;
}
