#include <string.h>
#include "hgegli.h"

extern void hgeglSurfaceNop(HGEGLDisplay *d);

EGLDisplay hgeglDisplayFor(void *native, HGEGLState *s)
{
    HGEGLDisplay *d;
    int n = 0;

    if (s == 0)
        return 0;
    vgiMutexLock(s->displayLock);
    for (d = s->displays; d != 0; d = d->next, n++) {
        if (d->unk00 == (int)native) {
            vgiMutexUnlock(s->displayLock);
            return d->handle;
        }
    }
    d = vgiAllocTagged(hgeglTag(), sizeof(HGEGLDisplay));
    if (d == 0) {
        vgiMutexUnlock(s->displayLock);
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    memset(d, 0, sizeof(HGEGLDisplay));
    d->handle = (EGLDisplay)(n + 1);
    d->next = s->displays;
    d->unk00 = (int)native;
    s->displays = d;
    vgiMutexUnlock(s->displayLock);
    return d->handle;
}

void hgeglDisplayDestroy(HGEGLDisplay *d, HGEGLState *s)
{
    HGEGLDisplay *p;

    if (s != 0) {
        vgiMutexLock(s->displayLock);
        if (s->displays == d)
            s->displays = d->next;
        else {
            p = s->displays;
            while (p->next != 0 && p->next != d)
                p = p->next;
            if (p->next != 0)
                p->next = p->next->next;
        }
        hgeglSurfaceNop(d);
        vgiFreeTagged(hgeglTag(), d);
        vgiMutexUnlock(s->displayLock);
    }
}
