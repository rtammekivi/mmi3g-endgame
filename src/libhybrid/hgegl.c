#include "hgegli.h"

int eglGetError(void)
{
    HGEGLState *s = hgeglGetState();
    HGEGLThread *t;
    int e;

    if (s == 0)
        return EGL_BAD_ALLOC;
    t = hgeglFindThread();
    if (t == 0) {
        if (s->owner != vgiThreadSelf())
            return EGL_SUCCESS;
        return s->error;
    }
    if (t->id == s->owner) {
        t->error = s->error;
        s->error = EGL_SUCCESS;
        s->owner = 0;
    }
    e = t->error;
    t->error = EGL_SUCCESS;
    return e;
}

int eglInitialize(EGLDisplay dpy, int *major, int *minor)
{
    HGEGLState *s = hgeglGetState();
    HGEGLDisplay *d;

    if (s == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, hgeglGetThread());
    d = hgeglGetDisplay(dpy, s);
    if (d == 0) {
        hgeglSetError(EGL_BAD_DISPLAY, hgeglGetThread());
        return 0;
    }
    if (major != 0)
        *major = 1;
    if (minor != 0)
        *minor = 3;
    if (d->initialized == 0) {
        if (s->lock != 0) {
            hgeglRefInc(&s->lock->ref);
            vgiMutexLock(s->lock);
        }
        if (!hgeglDisplayInit(d)) {
            if (s->unk18 != 0) {
                vgiFreeTagged(hgeglTag(), s->unk18);
                s->unk18 = 0;
            }
            if (s->unk1c != 0) {
                vgiFreeTagged(hgeglTag(), s->unk1c);
                s->unk1c = 0;
            }
            if (s->unk14 != 0) {
                vgiFreeTagged(hgeglTag(), s->unk14);
                s->unk14 = 0;
            }
            if (s->lock != 0) {
                vgiMutexUnlock(s->lock);
                hgeglRefDec(&s->lock->ref);
            }
            hgeglSetError(EGL_NOT_INITIALIZED, hgeglGetThread());
            return 0;
        }
        if (s->lock != 0)
            vgiMutexUnlock(s->lock);
    }
    return 1;
}

int eglGetConfigs(EGLDisplay dpy, EGLConfig *configs, int size, int *num)
{
    HGEGLState *s = hgeglGetState();
    HGEGLDisplay *d;
    int n, i, count;

    if (s == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, hgeglGetThread());
    d = hgeglGetDisplay(dpy, s);
    n = hgeglConfigCount();
    count = 0;
    if (d == 0) {
        hgeglSetError(EGL_BAD_DISPLAY, hgeglGetThread());
        return 0;
    }
    if (d->initialized == 0) {
        hgeglSetError(EGL_NOT_INITIALIZED, hgeglGetThread());
        return 0;
    }
    if (num == 0) {
        hgeglSetError(EGL_BAD_PARAMETER, hgeglGetThread());
        return 0;
    }
    for (i = 1; i < n + 1; i++) {
        if (configs != 0 && count >= size)
            break;
        if (hgeglConfigValid((EGLConfig)i, s)) {
            if (configs != 0)
                configs[count] = (EGLConfig)i;
            count++;
        }
    }
    *num = count;
    return 1;
}

int eglGetConfigAttrib(EGLDisplay dpy, EGLConfig config, int attribute, int *value)
{
    HGEGLState *s = hgeglGetState();
    HGEGLDisplay *d;
    int max, i;
    int attrs[29];

    if (s == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, hgeglGetThread());
    d = hgeglGetDisplay(dpy, s);
    if (d == 0) {
        hgeglSetError(EGL_BAD_DISPLAY, hgeglGetThread());
        return 0;
    }
    if (d->initialized == 0) {
        hgeglSetError(EGL_NOT_INITIALIZED, hgeglGetThread());
        return 0;
    }
    if (!hgeglConfigValid(config, s)) {
        hgeglSetError(EGL_BAD_CONFIG, hgeglGetThread());
        return 0;
    }
    if (value == 0) {
        hgeglSetError(EGL_BAD_PARAMETER, hgeglGetThread());
        return 0;
    }
    max = hgeglConfigMaxSize(config, s);
    if (max < 0) {
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    switch (attribute) {
    case EGL_MAX_PBUFFER_HEIGHT:
    case EGL_MAX_PBUFFER_WIDTH:
        *value = max;
        return 1;
    case EGL_MAX_PBUFFER_PIXELS:
        *value = max * max;
        return 1;
    case EGL_MIN_SWAP_INTERVAL:
    case EGL_MAX_SWAP_INTERVAL:
        *value = 1;
        return 1;
    }
    i = hgeglAttribIndex(attribute);
    if (i == -1) {
        hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
        return 0;
    }
    hgeglConfigGet(attrs, config, s);
    if (attribute == EGL_BUFFER_SIZE)
        *value = attrs[3] + attrs[2] + attrs[4] + attrs[1] + attrs[24];
    else
        *value = attrs[i];
    return 1;
}

int eglChooseConfig(EGLDisplay dpy, const int *attribs, EGLConfig *configs, int size, int *num)
{
    return 0;
}

EGLSurface eglCreatePbufferSurface(EGLDisplay dpy, EGLConfig config, const int *attribs)
{
    return 0;
}

int eglDestroySurface(EGLDisplay dpy, EGLSurface surface)
{
    HGEGLState *s = hgeglGetState();
    HGEGLDisplay *d;
    HGEGLSurface *sf;
    HGEGLLock *l;

    if (s == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, hgeglGetThread());
    d = hgeglGetDisplay(dpy, s);
    if (d == 0) {
        hgeglSetError(EGL_BAD_DISPLAY, hgeglGetThread());
        return 0;
    }
    if (d->initialized == 0) {
        hgeglSetError(EGL_NOT_INITIALIZED, hgeglGetThread());
        return 0;
    }
    sf = hgeglFindSurface(d, surface);
    if (sf == 0) {
        hgeglSetError(EGL_BAD_SURFACE, hgeglGetThread());
        return 0;
    }
    l = sf->lock;
    if (hgeglRefKill(&sf->ref)) {
        vgiMutexLock(d->mutex);
        hgeglSurfaceRemove(sf, s);
        vgiMutexUnlock(d->mutex);
        hgeglRefDec(&l->ref);
        hgeglLockRelease(l);
    } else
        hgeglLockUnlock(l);
    return 1;
}

int eglBindAPI(int api)
{
    HGEGLThread *t = hgeglGetThread();

    if (t == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, t);
    if (!hgeglValidAPI(api)) {
        hgeglSetError(EGL_BAD_PARAMETER, hgeglGetThread());
        return 0;
    }
    if (api == EGL_OPENVG_API) {
        if (!hgeglHasAPI(1, t->state)) {
            hgeglSetError(EGL_BAD_PARAMETER, hgeglGetThread());
            return 0;
        }
    } else if (api == EGL_OPENGL_ES_API) {
        if (!hgeglHasAPI(0, t->state) && !hgeglHasAPI(2, t->state)) {
            hgeglSetError(EGL_BAD_PARAMETER, hgeglGetThread());
            return 0;
        }
    }
    t->api = api;
    return 1;
}
