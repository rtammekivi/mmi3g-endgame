#include "hgegli.h"

extern void hgeglSurfaceNop(HGEGLDisplay *d);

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
