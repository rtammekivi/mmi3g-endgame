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

static inline __attribute__((always_inline)) void hgeglSurfaceDetach(HGEGLSurface *sf, HGEGLContext *const c, HGEGLState *const s)
{
    void *native;
    void *vg;
    HGEGLFuncs *f;

    native = sf->image != 0 ? sf->image->handle : 0;
    vg = (void *)sf->unk5c;
    f = 0;
    if (native == c->native) if (native != 0) {
        void *a = sf->unk64;
        void *b = sf->window;

        if (sf->image != 0) {
            if (sf->image->kind == 1)
                f = s->gles1;
            else if (sf->image->kind == 2)
                f = s->gles2;
        }
        if (f != 0 && ((int (*)(void *, void *))f->unk30)(native, a) == 0)
            f->unbind(native, a, b);
    }
    sf->image = 0;
    sf->unk64 = 0;
    if (vg == c->vgContext) if (vg != 0) if (sf->vgImage != 0)
        ((void (*)(void *))s->vg->unk18[1])(vg);
}

void hgeglContextDestroy(HGEGLContext *const c, HGEGLDisplay *d)
{
    HGEGLState *const s = hgeglGetState();
    HGEGLLock *lock;

    if (c != 0) {
        lock = c->lock;
        if (hgeglRefDec(&c->ref) != 0) {
            if (d->surfaceLock != 0) {
                HGEGLSurface *sf;

                vgiMutexLock(d->surfaceLock);
                for (sf = d->surfaces; sf != 0; sf = sf->next)
                    if (sf->type == 1)
                        hgeglSurfaceDetach(sf, c, s);
                vgiMutexUnlock(d->surfaceLock);
            }
            {
                HGEGLLock *l = d->contextLock;

                hgeglRefInc(&l->ref);
                vgiMutexLock(l);
                hgeglContextRemove(c, s);
                if (lock->ref.count == 0)
                    hgeglLockRelease(lock);
                if (hgeglLockUnlock(l) != 0)
                    d->contextLock = 0;
            }
        }
    }
}
