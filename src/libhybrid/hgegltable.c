#include <string.h>
#include "hgegli.h"

typedef void (*HGEGLInit)(HGEGLFuncs *f);

extern HGEGLInit hgeglBackendInit(int api, HGEGLState *s);

int hgeglTable16Full(void **t)
{
    unsigned i;

    if (t == 0)
        return 0;
    for (i = 0; i <= 15; i++) {
        if (t[i] == 0)
            return 0;
    }
    return 1;
}

int hgeglTable15Full(void **t)
{
    unsigned i;

    if (t == 0)
        return 0;
    for (i = 0; i <= 14; i++) {
        if (t[i] == 0)
            return 0;
    }
    return 1;
}

void hgeglLoadVG(HGEGLState *s, int which)
{
    if (s->vg == 0)
        hgeglLoadGLES(s, 1);
}

void hgeglLoadGLES(HGEGLState *s, unsigned which)
{
    HGEGLLock *lock = s->lock;
    HGEGLInit init;

    if (which > 2)
        return;
    vgiMutexLock(lock);
    if (which == 1) {
        if (s->vg != 0) {
            vgiMutexUnlock(lock);
            return;
        }
        s->vg = vgiAllocTagged(hgeglTag(), 0x40);
        if (s->vg == 0) {
            vgiMutexUnlock(lock);
            return;
        }
        init = hgeglBackendInit(1, s);
        if (init != 0) {
            memset(s->vg, 0, 0x40);
            init(s->vg);
            if (!hgeglTable16Full((void **)s->vg)) {
                vgiFreeTagged(hgeglTag(), s->vg);
                s->vg = 0;
            }
        } else {
            vgiFreeTagged(hgeglTag(), s->vg);
            s->vg = 0;
        }
    } else if (which == 0) {
        if (s->gles1 != 0) {
            vgiMutexUnlock(lock);
            return;
        }
        s->gles1 = vgiAllocTagged(hgeglTag(), 0x3c);
        if (s->gles1 == 0) {
            vgiMutexUnlock(lock);
            return;
        }
        init = hgeglBackendInit(0, s);
        if (init != 0) {
            memset(s->gles1, 0, 0x3c);
            init(s->gles1);
            if (!hgeglTable15Full((void **)s->gles1)) {
                vgiFreeTagged(hgeglTag(), s->gles1);
                s->gles1 = 0;
            }
        } else {
            vgiFreeTagged(hgeglTag(), s->gles1);
            s->gles1 = 0;
        }
    } else if (which == 2) {
        if (s->gles2 != 0) {
            vgiMutexUnlock(lock);
            return;
        }
        s->gles2 = vgiAllocTagged(hgeglTag(), 0x3c);
        if (s->gles2 == 0) {
            vgiMutexUnlock(lock);
            return;
        }
        init = hgeglBackendInit(2, s);
        if (init != 0) {
            memset(s->gles2, 0, 0x3c);
            init(s->gles2);
            if (!hgeglTable15Full((void **)s->gles2)) {
                vgiFreeTagged(hgeglTag(), s->gles2);
                s->gles2 = 0;
            }
        } else {
            vgiFreeTagged(hgeglTag(), s->gles2);
            s->gles2 = 0;
        }
    }
    vgiMutexUnlock(lock);
}
