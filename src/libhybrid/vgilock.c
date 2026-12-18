#include "hgegli.h"

void vgiLock(unsigned api)
{
    HGEGLThread *t = hgeglGetThread();
    HGEGLContext *c;

    if ((t == 0) | (api > 2))
        return;
    c = 0;
    if (api == 0 && t->context2 != 0 && t->context2->kind == 1)
        c = t->context2;
    if (api == 2 && t->context2 != 0 && t->context2->kind == 2)
        c = t->context2;
    if (api == 1 && t->context != 0)
        c = t->context;
    vgiMutexLock(c->lock);
}

void vgiUnlock(unsigned api)
{
    HGEGLThread *t = hgeglGetThread();
    HGEGLContext *c;

    if ((t == 0) | (api > 2))
        return;
    c = 0;
    if (api == 0 && t->context2 != 0 && t->context2->kind == 1)
        c = t->context2;
    if (api == 2 && t->context2 != 0 && t->context2->kind == 2)
        c = t->context2;
    if (api == 1 && t->context != 0)
        c = t->context;
    vgiMutexUnlock(c->lock);
}

VGIContext *vgiGetContext(unsigned api)
{
    HGEGLThread *t = hgeglGetThread();

    if (t == 0)
        return 0;
    if (api == 0 && t->context2 != 0 && t->context2->kind == 1)
        return t->context2->native;
    if (api == 2 && t->context2 != 0 && t->context2->kind == 2)
        return t->context2->native;
    if (api == 1 && t->context != 0)
        return t->context->vgContext;
    return 0;
}
