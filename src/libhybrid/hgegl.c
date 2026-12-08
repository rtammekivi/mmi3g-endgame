#include <string.h>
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
            if (s->gles1 != 0) {
                vgiFreeTagged(hgeglTag(), s->gles1);
                s->gles1 = 0;
            }
            if (s->gles2 != 0) {
                vgiFreeTagged(hgeglTag(), s->gles2);
                s->gles2 = 0;
            }
            if (s->vg != 0) {
                vgiFreeTagged(hgeglTag(), s->vg);
                s->vg = 0;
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

static __inline__ int hgeglInRange(int x, int lo, int hi)
{
    return (unsigned)(x - lo) <= (unsigned)(hi - lo);
}

int eglChooseConfig(EGLDisplay dpy, const int *attribs, EGLConfig *configs, int size, int *num)
{
    HGEGLState *s;
    HGEGLDisplay *d;
    void *pixmap = 0;
    int byId = 0;
    int id = 0;

    s = hgeglGetState();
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
    if (num == 0) {
        hgeglSetError(EGL_BAD_PARAMETER, hgeglGetThread());
        return 0;
    }
    {
        int attrs[29] = { 0, 0, 0, 0, 0, EGL_DONT_CARE, EGL_DONT_CARE, 0, 0, EGL_DONT_CARE, EGL_DONT_CARE,
            EGL_DONT_CARE, 0, 0, 0, 4, EGL_NONE, EGL_DONT_CARE, EGL_DONT_CARE, EGL_DONT_CARE, EGL_DONT_CARE,
            EGL_DONT_CARE, EGL_DONT_CARE, EGL_DONT_CARE, 0, EGL_RGB_BUFFER, 1, 0, 0 };
        int cand[29];

        if (attribs != 0) {
            while (*attribs != EGL_NONE) {
                int attr = *attribs++;
                int value = *attribs++;

                if (attr == EGL_MATCH_NATIVE_PIXMAP) {
                    if (value != EGL_DONT_CARE) {
                        pixmap = (void *)value;
                        if (!hgeglValidPixmap(pixmap)) {
                            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
                            return 0;
                        }
                    }
                } else {
                    int k = hgeglAttribIndex(attr);

                    if (attr == EGL_CONFIG_ID && value != EGL_DONT_CARE) {
                        byId = 1;
                        id = value;
                    }
                    if (k == -1) {
                        hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
                        return 0;
                    }
                    attrs[k] = value;
                    if (attrs[16] != EGL_DONT_CARE && attrs[16] != EGL_NONE && attrs[16] != EGL_TRANSPARENT_RGB) {
                        hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
                        return 0;
                    }
                    if (attrs[5] != EGL_DONT_CARE && attrs[5] != EGL_NONE && attrs[5] != EGL_SLOW_CONFIG
                        && attrs[5] != EGL_NON_CONFORMANT_CONFIG) {
                        hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
                        return 0;
                    }
                    if (attrs[25] != EGL_DONT_CARE && attrs[25] != EGL_RGB_BUFFER
                        && attrs[25] != EGL_LUMINANCE_BUFFER) {
                        hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
                        return 0;
                    }
                }
            }
        }
        {
            int count = 0;
            int n = hgeglConfigCount();
            EGLConfig *list = 0;
            int i;

            if (byId) {
                if (hgeglConfigValid((EGLConfig)id, s) && size > 0) {
                    if (configs != 0)
                        *configs = (EGLConfig)id;
                    count++;
                }
                *num = count;
                return 1;
            }
            if (configs != 0)
                list = vgiAllocTagged(hgeglTag(), n * 4);
            if (configs == 0 || list != 0) {
                for (i = 1; i <= n; i++) {
                    EGLConfig c = (EGLConfig)i;

                    hgeglConfigGet(cand, c, s);
                    if (hgeglConfigValid(c, s) && hgeglConfigMatches(cand, attrs)
                        && (pixmap == 0 || hgeglPixmapMatches(c, pixmap))) {
                        if (list != 0)
                            list[count] = c;
                        count++;
                    }
                }
                if (count > 1 && list != 0)
                    hgeglConfigSort(list, count, attrs, s);
                if (configs != 0) {
                    int m = size;

                    if (count < size)
                        m = count;
                    count = m;
                    memcpy(configs, list, count * 4);
                }
                *num = count;
                if (list != 0)
                    vgiFreeTagged(hgeglTag(), list);
                return 1;
            } else {
                int k = 0;
                int m = hgeglConfigCount();
                int j;

                for (j = 1; j <= m; j++) {
                    EGLConfig c;

                    if (configs != 0 && k == size)
                        break;
                    c = hgeglConfigPick(attrs, configs, k, pixmap, s, j);
                    if (hgeglConfigValid(c, s)) {
                        if (configs != 0)
                            configs[k] = c;
                        k++;
                    }
                }
                *num = k;
                return 1;
            }
        }
    }
}

static __inline__ int hgeglFloorPow2(unsigned x)
{
    int n = 0;

    if (x <= 0xffff)
        n = 16;
    else
        x >>= 16;
    if (x <= 0xff)
        n += 8;
    else
        x >>= 8;
    if (x <= 0xf)
        n += 4;
    else
        x >>= 4;
    if (x <= 3)
        n += 2;
    else
        x >>= 2;
    n += 2 >> x;
    return 1 << (31 - n);
}

EGLSurface eglCreatePbufferSurface(EGLDisplay dpy, EGLConfig config, const int *attribs)
{
    int attrs[29];
    int fmt[24];
    int cfg[29];
    int renderable, surfaceType;
    HGEGLState *s;
    HGEGLDisplay *d;
    void *mem;
    int width, height, largest, texFormat, texTarget, mipmap, colorSpace, alphaFormat;
    HGEGLSurface *sf;
    int max, stride, size;
    void *buffer;

    s = hgeglGetState();
    if (s == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, hgeglGetThread());
    d = hgeglGetDisplay(dpy, s);
    width = 0;
    height = 0;
    largest = 0;
    texFormat = texTarget = EGL_NO_TEXTURE;
    mipmap = 0;
    colorSpace = EGL_VG_COLORSPACE_sRGB;
    alphaFormat = EGL_VG_ALPHA_FORMAT_NONPRE;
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
    eglGetConfigAttrib(dpy, config, EGL_RENDERABLE_TYPE, &renderable);
    while (attribs != 0 && *attribs != EGL_NONE) {
        int attr = *attribs++;
        int value = *attribs++;

        switch (attr) {
        case EGL_WIDTH:
            width = value;
            if (value >= 0)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_HEIGHT:
            height = value;
            if (value >= 0)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_LARGEST_PBUFFER:
            largest = value != 0;
            if (hgeglIsBoolean(largest))
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_TEXTURE_FORMAT:
            texFormat = value;
            if ((renderable & 1) && (unsigned)(value - EGL_NO_TEXTURE) <= EGL_TEXTURE_RGBA - EGL_NO_TEXTURE)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_TEXTURE_TARGET:
            texTarget = value;
            if (!(renderable & 1) || (value != EGL_NO_TEXTURE && value != EGL_TEXTURE_2D)) {
                hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
                return 0;
            }
            break;
        case EGL_MIPMAP_TEXTURE:
            mipmap = value != 0;
            if ((renderable & 1) && hgeglIsBoolean(mipmap))
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_VG_COLORSPACE:
            colorSpace = value;
            if ((renderable & EGL_OPENVG_BIT)
                && (unsigned)(value - EGL_VG_COLORSPACE_sRGB) <= EGL_VG_COLORSPACE_LINEAR - EGL_VG_COLORSPACE_sRGB)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_VG_ALPHA_FORMAT:
            alphaFormat = value;
            if ((renderable & EGL_OPENVG_BIT)
                && (unsigned)(value - EGL_VG_ALPHA_FORMAT_NONPRE) <= EGL_VG_ALPHA_FORMAT_PRE - EGL_VG_ALPHA_FORMAT_NONPRE)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        default:
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        }
    }
    max = hgeglConfigMaxSize(config, s);
    if (width > max || height > max) {
        if (largest && max > 0) {
            int m = width;

            if (max < width)
                m = max;
            width = m;
            m = height;
            if (max < height)
                m = max;
            height = m;
        } else {
            hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
            return 0;
        }
    }
    if (width < 0 || height < 0 || (largest & ~1) != 0) {
        hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
        return 0;
    }
    if ((texTarget == EGL_NO_TEXTURE) != (texFormat == EGL_NO_TEXTURE)) {
        hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
        return 0;
    }
    if (texTarget == EGL_TEXTURE_2D) {
        if (largest) {
            if (width > 0)
                width = hgeglFloorPow2(width);
            if (height > 0)
                height = hgeglFloorPow2(height);
        } else if ((width & (width - 1)) != 0 || (height & (height - 1)) != 0) {
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        }
    }
    eglGetConfigAttrib(dpy, config, EGL_SURFACE_TYPE, &surfaceType);
    if (!(surfaceType & EGL_PBUFFER_BIT)) {
        hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
        return 0;
    }
    if (colorSpace == EGL_VG_COLORSPACE_LINEAR && !(surfaceType & EGL_VG_COLORSPACE_LINEAR_BIT)) {
        hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
        return 0;
    }
    if (alphaFormat == EGL_VG_ALPHA_FORMAT_PRE && !(surfaceType & EGL_VG_ALPHA_FORMAT_PRE_BIT)) {
        hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
        return 0;
    }
    mem = vgiAllocTagged(hgeglTag(), sizeof(HGEGLSurface));
    if (mem == 0) {
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    sf = mem;
    memset(sf, 0, sizeof *sf);
    sf->flags.largest = largest;
    sf->flags.mipmap = mipmap;
    sf->u4c.texFormat = texFormat;
    sf->texTarget = texTarget;
    sf->window = 0;
    sf->vgImage = 0;
    sf->colorSpace = colorSpace;
    sf->alphaFormat = alphaFormat;
    sf->type = 1;
    sf->config = config;
    sf->unk08 = width;
    sf->unk0c = height;
    sf->unk2c = 0;
    sf->unk30 = 0;
    sf->unk34 = 0;
    buffer = 0;
    hgeglConfigGet(cfg, config, s);
    do {
        stride = width * (cfg[0] >> 3);
        size = height * stride;
        if (size != 0)
            buffer = vgiAllocTagged(hgeglTag(), size);
        if (buffer == 0) {
            if (!largest)
                height = 0;
            if (width <= 1)
                size = 0;
            width >>= 1;
            height >>= 1;
        }
    } while (buffer == 0 && size != 0);
    if (buffer == 0 && sf->unk08 > 0 && sf->unk0c > 0) {
        vgiFreeTagged(hgeglTag(), mem);
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    sf->buffer = buffer;
    sf->stride = stride;
    sf->unk08 = width;
    sf->unk0c = height;
    hgeglConfigGet(attrs, sf->config, s);
    hgeglSurfaceFormat(fmt, sf, attrs, s);
    sf->colorSpace = fmt[16];
    sf->alphaFormat = fmt[15];
    sf->lock = vgiAllocTagged(hgeglTag(), sizeof *sf->lock);
    if (sf->lock == 0) {
        if (sf->buffer != 0)
            vgiFreeTagged(hgeglTag(), sf->buffer);
        vgiFreeTagged(hgeglTag(), mem);
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    memset(sf->lock, 0, sizeof *sf->lock);
    hgeglRefInit(&sf->lock->ref);
    if (!vgiMutexInit(sf->lock)) {
        vgiFreeTagged(hgeglTag(), sf->lock);
        if (sf->buffer != 0)
            vgiFreeTagged(hgeglTag(), sf->buffer);
        vgiFreeTagged(hgeglTag(), mem);
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    hgeglRefInit(&sf->ref);
    vgiMutexLock(d->surfaceLock);
    hgeglSurfaceAdd(d, sf);
    vgiMutexUnlock(d->surfaceLock);
    return sf->handle;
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
        vgiMutexLock(d->surfaceLock);
        hgeglSurfaceRemove(sf, s);
        vgiMutexUnlock(d->surfaceLock);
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

EGLContext eglCreateContext(EGLDisplay dpy, EGLConfig config, EGLContext share, const int *attribs)
{
    int renderable;
    HGEGLState *s;
    HGEGLThread *t;
    HGEGLDisplay *d;
    HGEGLContext *sh, *c;
    HGEGLContext *first;
    void *native;
    int api, version;

    t = hgeglGetThread();
    s = t != 0 ? t->state : 0;
    if (s == 0 || t == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, t);
    if (t->api == EGL_NONE) {
        hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
        return 0;
    }
    d = hgeglGetDisplay(dpy, s);
    api = t->api;
    version = 1;
    if (d == 0) {
        hgeglSetError(EGL_BAD_DISPLAY, hgeglGetThread());
        return 0;
    }
    if (d->initialized == 0) {
        hgeglSetError(EGL_NOT_INITIALIZED, hgeglGetThread());
        return 0;
    }
    sh = hgeglFindContext(d, share);
    while (attribs != 0 && *attribs != EGL_NONE) {
        int attr = *attribs++;
        int value = *attribs++;

        if (attr == EGL_CONTEXT_CLIENT_VERSION) {
            version = value;
            if (api != EGL_OPENGL_ES_API) {
                hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
                hgeglUnlockAll(sh, 0, 0);
                return 0;
            }
        } else {
            hgeglUnlockAll(sh, 0, 0);
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        }
    }
    if (!hgeglValidVersion(api, version)) {
        hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
        hgeglUnlockAll(sh, 0, 0);
        return 0;
    }
    if (!hgeglContextMatches(share, sh, api, version)) {
        hgeglSetError(EGL_BAD_CONTEXT, hgeglGetThread());
        hgeglUnlockAll(sh, 0, 0);
        return 0;
    }
    if (!hgeglConfigValid(config, s)) {
        hgeglSetError(EGL_BAD_CONFIG, hgeglGetThread());
        hgeglUnlockAll(sh, 0, 0);
        return 0;
    }
    eglGetConfigAttrib(dpy, config, EGL_RENDERABLE_TYPE, &renderable);
    if (!((renderable & EGL_OPENGL_ES_BIT) && (api == EGL_OPENGL_ES_API && version == 1)
        || (renderable & EGL_OPENGL_ES2_BIT) && (api == EGL_OPENGL_ES_API && version == 2)
        || (renderable & EGL_OPENVG_BIT) && api == EGL_OPENVG_API)) {
        hgeglSetError(EGL_BAD_CONFIG, hgeglGetThread());
        hgeglUnlockAll(sh, 0, 0);
        return 0;
    }
    first = d->contexts;
    c = vgiAllocTagged(hgeglTag(), sizeof *c);
    if (c == 0) {
        if (sh != 0)
            hgeglLockUnlock(sh->lock);
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    memset(c, 0, sizeof *c);
    native = hgeglContextCreateNative(sh, first, api, s, version);
    if (native == 0) {
        vgiFreeTagged(hgeglTag(), c);
        if (sh != 0)
            hgeglLockUnlock(sh->lock);
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    if (sh != 0) {
        c->lock = sh->lock;
        hgeglRefInc(&c->lock->ref);
    } else {
        c->lock = vgiAllocTagged(hgeglTag(), sizeof *c->lock);
        if (c->lock == 0) {
            hgeglContextInit(c, native, api, version);
            hgeglContextUninit(c, s);
            vgiFreeTagged(hgeglTag(), c);
            hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
            return 0;
        }
        memset(c->lock, 0, sizeof *c->lock);
        if (!vgiMutexInit(c->lock)) {
            vgiFreeTagged(hgeglTag(), c->lock);
            hgeglContextInit(c, native, api, version);
            hgeglContextUninit(c, s);
            vgiFreeTagged(hgeglTag(), c);
            hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
            return 0;
        }
    }
    hgeglContextInit(c, native, api, version);
    c->config = config;
    hgeglRefInit(&c->ref);
    vgiMutexLock(d->contextLock);
    hgeglContextAdd(d, c);
    vgiMutexUnlock(d->contextLock);
    if (sh != 0) {
        EGLContext h = c->handle;

        hgeglRefDec(&sh->lock->ref);
        vgiMutexUnlock(sh->lock);
        return h;
    }
    return c->handle;
}

EGLDisplay eglGetDisplay(void *native)
{
    HGEGLState *s = hgeglGetState();

    if (s == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, hgeglGetThread());
    if (!hgeglValidNative(native))
        return 0;
    return hgeglDisplayFor(native, s);
}

int eglDestroyContext(EGLDisplay dpy, EGLContext ctx)
{
    HGEGLState *s = hgeglGetState();
    HGEGLDisplay *d;
    HGEGLContext *c;
    HGEGLLock *l;
    int last;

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
    c = hgeglFindContext(d, ctx);
    if (c == 0) {
        hgeglSetError(EGL_BAD_CONTEXT, hgeglGetThread());
        return 0;
    }
    l = c->lock;
    if (hgeglRefKill(&c->ref)) {
        last = --l->ref.count == 0;
        c->ref.count++;
        hgeglContextDestroy(c, d);
        if (!last)
            hgeglLockUnlock(l);
    } else
        hgeglLockUnlock(l);
    return 1;
}

int eglTerminate(EGLDisplay dpy)
{
    HGEGLState *s = hgeglGetState();
    HGEGLDisplay *d;
    HGEGLSurface *sf, *nsf;
    HGEGLContext *c, *nc;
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
        hgeglSetError(EGL_SUCCESS, hgeglGetThread());
        return 1;
    }
    d->initialized = 0;
    vgiMutexLock(d->surfaceLock);
    for (sf = d->surfaces; sf != 0; sf = nsf) {
        l = sf->lock;
        vgiMutexLock(l);
        hgeglRefInc(&l->ref);
        nsf = sf->next;
        if (hgeglRefKill(&sf->ref)) {
            hgeglSurfaceRemove(sf, s);
            hgeglRefDec(&l->ref);
            hgeglLockRelease(l);
        } else
            hgeglLockUnlock(l);
    }
    if (hgeglRefKill(&d->surfaceLock->ref)) {
        HGEGLLock *m = d->surfaceLock;

        vgiMutexUnlock(m);
        d->surfaceLock = 0;
        vgiMutexDestroy(m);
        vgiFreeTagged(hgeglTag(), m);
    } else
        vgiMutexUnlock(d->surfaceLock);
    vgiMutexLock(d->contextLock);
    for (c = d->contexts; c != 0; c = nc) {
        HGEGLLock *cl = c->lock;

        vgiMutexLock(cl);
        hgeglRefInc(&cl->ref);
        nc = c->next;
        if (hgeglRefKill(&c->ref)) {
            hgeglContextRemove(c, s);
            hgeglRefDec(&cl->ref);
            if (cl->ref.count == 0)
                hgeglLockRelease(cl);
            else
                hgeglLockUnlock(cl);
        } else
            hgeglLockUnlock(cl);
    }
    if (hgeglRefKill(&d->contextLock->ref)) {
        vgiMutexUnlock(d->contextLock);
        vgiMutexDestroy(d->contextLock);
        vgiFreeTagged(hgeglTag(), d->contextLock);
        d->contextLock = 0;
    } else
        vgiMutexUnlock(d->contextLock);
    hgeglRefDec(&s->lock->ref);
    if (hgeglRefKill(&d->ref))
        hgeglDisplayDestroy(d, s);
    return 1;
}

int hgeglSurfaceCheckNative(HGEGLSurface *sf)
{
    switch (sf->type) {
    case 0:
        if (!hgeglValidWindow(sf->window)) {
            hgeglSetError(EGL_BAD_NATIVE_WINDOW, hgeglGetThread());
            return 0;
        }
        break;
    case 2:
        if (!hgeglValidPixmap(sf->u4c.pixmap)) {
            hgeglSetError(EGL_BAD_NATIVE_PIXMAP, hgeglGetThread());
            return 0;
        }
        break;
    }
    return 1;
}

int eglMakeCurrent(EGLDisplay dpy, EGLSurface draw, EGLSurface read, EGLContext ctx)
{
    HGEGLLock *l0, *l1, *l2;
    HGEGLThread *t, *cur;
    HGEGLState *s;
    HGEGLDisplay *d;
    HGEGLSurface *sfd, *sfr;
    int flushGL, flushVG;
    HGEGLFuncs *glf, *cglf;
    int all;
    HGEGLContext *c;
    int none;

    s = hgeglGetState();
    if (s == 0)
        return 0;
    t = hgeglCurrentThread();
    if (t == 0) {
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    cur = t;
    hgeglSetError(EGL_SUCCESS, cur);
    d = hgeglGetDisplay(dpy, s);
    sfd = hgeglFindSurface(d, draw);
    c = hgeglFindContext(d, ctx);
    flushGL = 0;
    flushVG = 0;
    glf = 0;
    cglf = 0;
    l0 = 0;
    l1 = 0;
    l2 = 0;
    if (draw != read)
        sfr = hgeglFindSurface(d, read);
    else
        sfr = sfd;
    all = 0;
    if (draw != 0 && read != 0 && ctx != 0)
        all = 1;
    none = ((int)draw | (int)read | (int)ctx) == 0;
    if (d == 0 && !none) {
        hgeglSetError(EGL_BAD_DISPLAY, hgeglGetThread());
        hgeglUnlockAll(c, sfd, sfr);
        return 0;
    }
    if (ctx != 0 && c == 0) {
        hgeglSetError(EGL_BAD_CONTEXT, hgeglGetThread());
        hgeglUnlockAll(c, sfd, sfr);
        return 0;
    }
    if (read != 0 && sfr == 0) {
        hgeglSetError(EGL_BAD_SURFACE, hgeglGetThread());
        hgeglUnlockAll(c, sfd, sfr);
        return 0;
    }
    if (draw != 0 && sfd == 0) {
        hgeglSetError(EGL_BAD_SURFACE, hgeglGetThread());
        hgeglUnlockAll(c, sfd, sfr);
        return 0;
    }
    if (d != 0 && !none && d->initialized == 0) {
        hgeglSetError(EGL_NOT_INITIALIZED, hgeglGetThread());
        hgeglUnlockAll(c, sfd, sfr);
        return 0;
    }
    if (!all && !none) {
        hgeglUnlockAll(c, sfd, sfr);
        hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
        return 0;
    }
    if (none) {
        if (cur->context2 != 0 && cur->context2->native != 0)
            flushGL = 1;
        if (cur->context != 0 && cur->context->vgContext != 0)
            flushVG = 1;
    } else {
        if (c->native != 0 && cur->context2 != 0 && cur->context2->native != 0)
            flushGL = 1;
        if (c->vgContext != 0 && cur->context != 0 && cur->context->vgContext != 0)
            flushVG = 1;
    }
    if (cur->context2 != 0) {
        if (cur->context2->kind == 1)
            glf = s->gles1;
        else if (cur->context2->kind == 2)
            glf = s->gles2;
    }
    if (c != 0 && c->native != 0) {
        if (c->kind == 1)
            cglf = s->gles1;
        else if (c->kind == 2)
            cglf = s->gles2;
    }
    if (flushGL) {
        glf->finish();
        ((void (*)(void))glf->unk18[0])();
    }
    if (flushVG) {
        if (c == 0 || c->lock != cur->context->lock)
            ((void (*)(void))s->vg->unk38)();
        else
            s->vg->flush(cur->context->vgContext);
    }
    if (all) {
        if (draw != read && (c == 0 || c->native == 0)) {
            hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
            hgeglUnlockAll(c, sfd, sfr);
            return 0;
        }
        if (c == 0) {
            hgeglSetError(EGL_BAD_CONTEXT, hgeglGetThread());
            hgeglUnlockAll(c, sfd, sfr);
            return 0;
        }
        if (sfd == 0 || sfr == 0) {
            hgeglSetError(EGL_BAD_SURFACE, hgeglGetThread());
            hgeglUnlockAll(c, sfd, sfr);
            return 0;
        }
        if (c->config != sfr->config || c->config != sfd->config) {
            hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
            hgeglUnlockAll(c, sfd, sfr);
            return 0;
        }
        if (c->owner != 0 && c->owner != t->id) {
            hgeglSetError(EGL_BAD_ACCESS, hgeglGetThread());
            hgeglUnlockAll(c, sfd, sfr);
            return 0;
        }
        if (c->native != 0) {
            if (sfd == cur->read || sfr == cur->read) {
                hgeglSetError(EGL_BAD_ACCESS, hgeglGetThread());
                hgeglUnlockAll(c, sfd, sfr);
                return 0;
            }
        } else {
            if (sfd == cur->draw || sfd == cur->read2) {
                hgeglSetError(EGL_BAD_ACCESS, hgeglGetThread());
                hgeglUnlockAll(c, sfd, sfr);
                return 0;
            }
        }
        if (sfd->type == 1) {
            HGEGLSurface *sf = sfd;

            if (sf->image != 0) {
                if (sf->image->kind == 1) {
                    if (((int (*)(void *, void *))s->gles1->unk30)(sf->image->handle, sf->unk64))
                        sf->image = 0;
                } else if (sf->image->kind == 2) {
                    if (((int (*)(void *, void *))s->gles2->unk30)(sf->image->handle, sf->unk64))
                        sf->image = 0;
                }
            }
            if (sf->image != 0) {
                hgeglSetError(EGL_BAD_SURFACE, hgeglGetThread());
                hgeglUnlockAll(c, sfd, sfr);
                return 0;
            }
        }
        if (sfr->type == 1) {
            HGEGLSurface *sf = sfr;

            if (sf->image != 0) {
                if (sf->image->kind == 1) {
                    if (((int (*)(void *, void *))s->gles1->unk30)(sf->image->handle, sf->unk64))
                        sf->image = 0;
                } else if (sf->image->kind == 2) {
                    if (((int (*)(void *, void *))s->gles2->unk30)(sf->image->handle, sf->unk64))
                        sf->image = 0;
                }
            }
            if (sf->image != 0) {
                hgeglSetError(EGL_BAD_SURFACE, hgeglGetThread());
                hgeglUnlockAll(c, sfd, sfr);
                return 0;
            }
        }
        if (!hgeglSurfaceCheckNative(sfd) || !hgeglSurfaceCheckNative(sfr)) {
            hgeglUnlockAll(c, sfd, sfr);
            return 0;
        }
        if (sfd->owner != 0 && sfd->owner != t->id) {
            hgeglSetError(EGL_BAD_ACCESS, hgeglGetThread());
            hgeglUnlockAll(c, sfd, sfr);
            return 0;
        }
        if (sfr->owner != 0 && sfr->owner != t->id) {
            hgeglSetError(EGL_BAD_ACCESS, hgeglGetThread());
            hgeglUnlockAll(c, sfd, sfr);
            return 0;
        }
        if (c->native != 0) {
            if (!hgeglBindGL(c->native, sfd, sfr, 1, cur, cglf)) {
                hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
                hgeglUnlockAll(c, sfd, sfr);
                return 0;
            }
            hgeglRefInc(&sfd->ref);
            hgeglRefInc(&sfr->ref);
            sfd->owner = t->id;
            sfr->owner = t->id;
        }
        if (c->vgContext != 0) {
            if (sfd->type == 1) {
                HGEGLSurface *sf = sfd;

                if (sf->vgImage != 0 && ((int (*)(int, void *))s->vg->unbind)(sf->unk5c, sf->vgImage)) {
                    hgeglSetError(EGL_BAD_ACCESS, hgeglGetThread());
                    hgeglUnlockAll(c, sfd, sfr);
                    return 0;
                }
                sf->unk5c = (int)c->vgContext;
            }
            if (!hgeglBindVG(c->vgContext, sfd, 1, cur)) {
                hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
                hgeglUnlockAll(c, sfd, sfr);
                return 0;
            }
            hgeglRefInc(&sfd->ref);
            sfd->owner = t->id;
        }
        hgeglRefInc(&c->ref);
        c->owner = t->id;
    }
    if (cur->context2 != 0 && ((none && cur->api == EGL_OPENGL_ES_API) || (c != 0 && c->native != 0))) {
        if (cur->draw != sfd && cur->draw != sfr) {
            l0 = cur->draw->lock;
            vgiMutexLock(l0);
            hgeglRefInc(&l0->ref);
        }
        if (cur->read2 != sfr && cur->read2 != sfd && cur->draw != cur->read2) {
            l1 = cur->read2->lock;
            vgiMutexLock(l1);
            hgeglRefInc(&l1->ref);
        }
        if ((cur->context2 != c && c != 0 && cur->context2->lock != c->lock) || (c == 0 && cur->context2 != 0)) {
            l2 = cur->context2->lock;
            vgiMutexLock(l2);
            hgeglRefInc(&l2->ref);
        }
        if (cur->context2 != c || none)
            cur->context2->owner = 0;
        if (cur->read2 != sfr || none)
            cur->read2->owner = 0;
        if (cur->draw != sfd || none)
            cur->draw->owner = 0;
        if (cur->context2 != 0 && cur->context2->ref.count == 1 && cur->context2->ref.dead == 1) {
            if (l2 != 0) {
                l2->ref.count--;
                if (l2->ref.count == 0)
                    l2 = 0;
            } else
                cur->context2->lock->ref.count--;
        }
        hgeglSurfaceRelease(cur->draw);
        hgeglSurfaceRelease(cur->read2);
        hgeglContextDestroy(cur->context2, cur->display);
        if (l2 != 0)
            hgeglLockUnlock(l2);
        if (l1 != 0)
            hgeglLockUnlock(l1);
        if (l0 != 0)
            hgeglLockUnlock(l0);
    }
    if (c != 0 && c->native != 0) {
        cur->context2 = c;
        cur->draw = sfd;
        cur->read2 = sfr;
    }
    if (cur->context != 0 && ((none && cur->api == EGL_OPENVG_API) || (c != 0 && c->vgContext != 0))) {
        if (cur->read != sfd) {
            l0 = cur->read->lock;
            vgiMutexLock(l0);
            hgeglRefInc(&l0->ref);
        }
        if ((cur->context != c && c != 0 && cur->context->lock != c->lock) || (c == 0 && cur->context != 0)) {
            l1 = cur->context->lock;
            vgiMutexLock(l1);
            hgeglRefInc(&l1->ref);
        }
        if (cur->context != c || none)
            cur->context->owner = 0;
        if (cur->read != sfd || none)
            cur->read->owner = 0;
        if (cur->context != 0 && cur->context->ref.count == 1 && cur->context->ref.dead == 1) {
            if (l1 != 0) {
                l1->ref.count--;
                if (l1->ref.count == 0)
                    l1 = 0;
            } else
                cur->context->lock->ref.count--;
        }
        hgeglContextDestroy(cur->context, cur->display);
        hgeglSurfaceRelease(cur->read);
        if (l1 != 0)
            hgeglLockUnlock(l1);
        if (l0 != 0)
            hgeglLockUnlock(l0);
    }
    if (c != 0 && c->vgContext != 0) {
        cur->context = c;
        cur->read = sfd;
    }
    if (none) {
        if (cur->api == EGL_OPENVG_API) {
            cur->context = 0;
            cur->read = 0;
        } else if (cur->api == EGL_OPENGL_ES_API) {
            cur->context2 = 0;
            cur->draw = 0;
            cur->read2 = 0;
        }
    }
    if (none && cur->context2 == 0 && cur->context == 0) {
        if (cur->display != 0 && hgeglRefDec(&cur->display->ref))
            hgeglDisplayDestroy(cur->display, s);
        cur->display = 0;
    } else if (!none) {
        if (cur->display != d) {
            if (cur->display != 0 && hgeglRefDec(&cur->display->ref))
                hgeglDisplayDestroy(cur->display, s);
            hgeglRefInc(&d->ref);
        }
        cur->display = d;
    }
    if (all && c->viewportSet == 0 && c->native != 0 && cglf != 0) {
        c->viewportSet = 1;
        ((void (*)(int, int, int, int))cglf->release)(0, 0, sfd->unk08, sfd->unk0c);
        ((void (*)(int, int, int, int))cglf->unk18[2])(0, 0, sfd->unk08, sfd->unk0c);
    }
    hgeglUnlockAll(c, sfd, sfr);
    {
        register int z __asm__("r1");

        __asm__ volatile ("" : "=z" (z));
    }
    return 1;
}

int eglWaitNative(int engine)
{
    HGEGLState *s = hgeglGetState();

    if (s == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, hgeglGetThread());
    if (engine == EGL_CORE_NATIVE_ENGINE)
        return 1;
    hgeglSetError(EGL_BAD_PARAMETER, hgeglGetThread());
    return 0;
}

int eglSwapBuffers(EGLDisplay dpy, EGLSurface surface)
{
    HGEGLThread *t = hgeglGetThread();
    HGEGLState *s = t != 0 ? t->state : 0;
    HGEGLDisplay *d;
    HGEGLSurface *sf;
    HGEGLContext *c, *c2;
    int ok;

    if (s == 0 || t == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, t);
    sf = 0;
    ok = 1;
    d = hgeglGetDisplay(dpy, s);
    if (d == 0) {
        hgeglSetError(EGL_BAD_DISPLAY, hgeglGetThread());
        return 0;
    }
    if (d->initialized == 0) {
        hgeglSetError(EGL_NOT_INITIALIZED, hgeglGetThread());
        return 0;
    }
    if (t->draw != 0 && t->draw->handle == surface)
        sf = t->draw;
    if (t->read != 0 && t->read->handle == surface)
        sf = t->read;
    if (sf == 0) {
        hgeglSetError(EGL_BAD_SURFACE, hgeglGetThread());
        return 0;
    }
    vgiMutexLock(sf->lock);
    hgeglRefInc(&sf->lock->ref);
    if (sf->lock->ref.dead) {
        hgeglLockUnlock(sf->lock);
        hgeglSetError(EGL_BAD_SURFACE, hgeglGetThread());
        return 0;
    }
    c = t->context;
    c2 = t->context2;
    if (c != 0) {
        vgiMutexLock(c->lock);
        hgeglRefInc(&c->lock->ref);
    }
    if (c2 != 0) {
        vgiMutexLock(c2->lock);
        hgeglRefInc(&c2->lock->ref);
    }
    if (!hgeglSurfaceFlush(sf, t, s)) {
        if (c != 0)
            hgeglLockUnlock(c->lock);
        if (c2 != 0)
            hgeglLockUnlock(c2->lock);
        hgeglLockUnlock(sf->lock);
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    if (sf->type == 0) {
        if (sf->unk08 != 0 && sf->unk0c != 0)
            hgeglSurfaceResolve(sf);
        if (!hgeglSurfacePost(sf, 1, t)) {
            hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
            ok = 0;
        }
    }
    if (c != 0)
        hgeglLockUnlock(c->lock);
    if (c2 != 0)
        hgeglLockUnlock(c2->lock);
    hgeglLockUnlock(sf->lock);
    return ok;
}

int eglReleaseThread(void)
{
    HGEGLState *s = hgeglGetState();
    HGEGLThread *t, *cur;
    HGEGLLock *l;
    int r;

    if (s == 0)
        return 0;
    t = hgeglGetThread();
    if (t == 0) {
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    cur = hgeglFindThread();
    t->api = EGL_OPENGL_ES_API;
    eglMakeCurrent(0, 0, 0, 0);
    t->api = EGL_OPENVG_API;
    r = eglMakeCurrent(0, 0, 0, 0);
    t->api = hgeglHasAPI(2, s) || hgeglHasAPI(0, s) ? EGL_OPENGL_ES_API : EGL_NONE;
    if (hgeglRefKill(&cur->ref))
        hgeglThreadDestroy(s, cur);
    l = s->lock;
    if (l != 0) {
        vgiMutexLock(l);
        if (l->ref.count == 0) {
            s->lock = 0;
            vgiMutexUnlock(l);
            vgiMutexDestroy(l);
            vgiFreeTagged(hgeglTag(), l);
            hgeglStateRelease(s);
        } else
            vgiMutexUnlock(l);
    }
    return r;
}

HGEGLState *hgeglGetState(void)
{
    HGEGLLock *l;

    if (hgeglState.lock == 0) {
        hgeglThread0.state = &hgeglState;
        l = vgiAllocTagged(hgeglTag(), sizeof *l);
        if (l == 0) {
            hgeglState.error = EGL_BAD_ALLOC;
            hgeglState.owner = vgiThreadSelf();
            return 0;
        }
        memset(l, 0, sizeof *l);
        hgeglRefInit(&l->ref);
        if (!vgiMutexInit(l)) {
            hgeglState.error = EGL_BAD_ALLOC;
            hgeglState.owner = vgiThreadSelf();
            vgiFreeTagged(hgeglTag(), l);
            return 0;
        }
        hgeglState.lock = l;
        hgeglStateInit(&hgeglState);
        hgeglState.threads->api = hgeglHasAPI(2, &hgeglState) || hgeglHasAPI(0, &hgeglState) ?
            EGL_OPENGL_ES_API : EGL_NONE;
    }
    if (hgeglState.displayLock == 0) {
        l = vgiAllocTagged(hgeglTag(), sizeof *l);
        if (l == 0) {
            hgeglState.error = EGL_BAD_ALLOC;
            hgeglState.owner = vgiThreadSelf();
            return 0;
        }
        memset(l, 0, sizeof *l);
        hgeglRefInit(&l->ref);
        if (!vgiMutexInit(l)) {
            hgeglState.error = EGL_BAD_ALLOC;
            hgeglState.owner = vgiThreadSelf();
            vgiFreeTagged(hgeglTag(), l);
            return 0;
        }
        hgeglState.displayLock = l;
    }
    return &hgeglState;
}

void hgeglThreadExit(void)
{
}

HGEGLThread *hgeglGetThread(void)
{
    HGEGLThread *t = hgeglCurrentThread();
    HGEGLThread *r;

    if (t == 0)
        r = 0;
    else
        r = t;
    return r;
}

unsigned hgeglTag(void)
{
    return 0xdeafcafe;
}

int hgeglStateFree(void)
{
    vgiMutexDestroy(hgeglState.displayLock);
    vgiFreeTagged(hgeglTag(), hgeglState.displayLock);
    hgeglState.displayLock = 0;
    hgeglState.threads->api = hgeglHasAPI(2, &hgeglState) || hgeglHasAPI(0, &hgeglState) ?
        EGL_OPENGL_ES_API : EGL_NONE;
    return 1;
}

EGLSurface eglCreateImageSurfaceHG(EGLDisplay dpy, void *buffer, EGLConfig config, const int *attribs)
{
    int attrs[29];
    int fmt[24];
    int renderable, surfaceType;
    HGEGLState *s;
    HGEGLDisplay *d;
    void *mem;
    int width, height, stride, shiftR, shiftG, shiftB, shiftA, colorSpace, alphaFormat;
    HGEGLSurface *sf;
    int max;

    s = hgeglGetState();
    if (s == 0)
        return 0;
    hgeglSetError(EGL_SUCCESS, hgeglGetThread());
    d = hgeglGetDisplay(dpy, s);
    width = 0;
    height = 0;
    stride = 0;
    shiftR = -1;
    shiftG = -1;
    shiftB = -1;
    shiftA = -1;
    colorSpace = EGL_VG_COLORSPACE_sRGB;
    alphaFormat = EGL_VG_ALPHA_FORMAT_NONPRE;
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
    if (buffer == 0) {
        hgeglSetError(EGL_BAD_PARAMETER, hgeglGetThread());
        return 0;
    }
    eglGetConfigAttrib(dpy, config, EGL_RENDERABLE_TYPE, &renderable);
    while (attribs != 0 && *attribs != EGL_NONE) {
        int attr = *attribs++;
        int value = *attribs++;

        switch (attr) {
        case EGL_WIDTH:
            width = value;
            if (value >= 0)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_HEIGHT:
            height = value;
            if (value >= 0)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_IMAGE_STRIDE_HG:
            stride = value;
            break;
        case EGL_IMAGE_SHIFT_R_HG:
            shiftR = value;
            if (value >= 0)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_IMAGE_SHIFT_G_HG:
            shiftG = value;
            if (value >= 0)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_IMAGE_SHIFT_B_HG:
            shiftB = value;
            if (value >= 0)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_IMAGE_SHIFT_A_HG:
            shiftA = value;
            if (value >= 0)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_IMAGE_UNK_HG:
            if (value >= 0)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_VG_COLORSPACE:
            colorSpace = value;
            if ((renderable & EGL_OPENVG_BIT)
                && (unsigned)(value - EGL_VG_COLORSPACE_sRGB) <= EGL_VG_COLORSPACE_LINEAR - EGL_VG_COLORSPACE_sRGB)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        case EGL_VG_ALPHA_FORMAT:
            alphaFormat = value;
            if ((renderable & EGL_OPENVG_BIT)
                && (unsigned)(value - EGL_VG_ALPHA_FORMAT_NONPRE) <= EGL_VG_ALPHA_FORMAT_PRE - EGL_VG_ALPHA_FORMAT_NONPRE)
                break;
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        default:
            hgeglSetError(EGL_BAD_ATTRIBUTE, hgeglGetThread());
            return 0;
        }
    }
    max = hgeglConfigMaxSize(config, s);
    if (width > max || height > max) {
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    eglGetConfigAttrib(dpy, config, EGL_SURFACE_TYPE, &surfaceType);
    if (!(surfaceType & EGL_PBUFFER_BIT)) {
        hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
        return 0;
    }
    mem = vgiAllocTagged(hgeglTag(), sizeof(HGEGLSurface));
    if (mem == 0) {
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    sf = mem;
    memset(sf, 0, sizeof *sf);
    sf->flags.largest = 0;
    sf->flags.mipmap = 0;
    sf->u4c.texFormat = EGL_NO_TEXTURE;
    sf->texTarget = EGL_NO_TEXTURE;
    sf->window = 0;
    sf->vgImage = 0;
    sf->flags.owner = 1;
    sf->flags.unk12 = shiftG == 0;
    sf->colorSpace = colorSpace;
    sf->alphaFormat = alphaFormat;
    sf->type = 1;
    sf->config = config;
    sf->unk2c = 0;
    sf->unk30 = 0;
    sf->unk34 = 0;
    sf->buffer = buffer;
    sf->stride = stride;
    sf->unk08 = width;
    sf->unk0c = height;
    hgeglConfigGet(attrs, config, s);
    hgeglSurfaceFormat(fmt, sf, attrs, s);
    if (s->vg != 0 && (attrs[26] & EGL_OPENVG_BIT))
        s->vg->format(fmt);
    if (shiftR != -1 && fmt[10] != shiftR) {
        hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
        vgiFreeTagged(hgeglTag(), mem);
        return 0;
    }
    if (shiftA != -1 && fmt[7] != shiftA) {
        hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
        vgiFreeTagged(hgeglTag(), mem);
        return 0;
    }
    if (shiftB != -1 && fmt[8] != shiftB) {
        hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
        vgiFreeTagged(hgeglTag(), mem);
        return 0;
    }
    if (shiftG != -1 && fmt[9] != shiftG) {
        hgeglSetError(EGL_BAD_MATCH, hgeglGetThread());
        vgiFreeTagged(hgeglTag(), mem);
        return 0;
    }
    sf->colorSpace = fmt[16];
    sf->alphaFormat = fmt[15];
    sf->lock = vgiAllocTagged(hgeglTag(), sizeof *sf->lock);
    if (sf->lock == 0) {
        vgiFreeTagged(hgeglTag(), mem);
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    memset(sf->lock, 0, sizeof *sf->lock);
    hgeglRefInit(&sf->lock->ref);
    if (!vgiMutexInit(sf->lock)) {
        vgiFreeTagged(hgeglTag(), sf->lock);
        vgiFreeTagged(hgeglTag(), mem);
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    hgeglRefInit(&sf->ref);
    vgiMutexLock(d->surfaceLock);
    hgeglSurfaceAdd(d, sf);
    vgiMutexUnlock(d->surfaceLock);
    return sf->handle;
}

void hgeglSetError(int error, HGEGLThread *t)
{
    HGEGLState *s;

    if (t != 0) {
        t->error = error;
        if (t->state != 0) {
            t->state->error = EGL_SUCCESS;
            t->state->owner = 0;
        }
    } else {
        s = hgeglGetState();
        if (s != 0) {
            s->error = EGL_BAD_ALLOC;
            s->owner = vgiThreadSelf();
        }
    }
}

void hgeglRefInit(HGEGLRef *r)
{
    r->count = 0;
    r->dead = 0;
}

void hgeglRefInc(HGEGLRef *r)
{
    r->count++;
}

int hgeglRefKill(HGEGLRef *r)
{
    r->dead = 1;
    return r->count == 0;
}

int hgeglRefDec(HGEGLRef *r)
{
    int last;

    r->count--;
    last = r->count == 0 && r->dead != 0;
    return last;
}

HGEGLThread *hgeglCurrentThread(void)
{
    return hgeglThreadFor(hgeglGetState());
}

HGEGLThread *hgeglThreadFor(HGEGLState *s)
{
    int self;
    HGEGLThread *t;

    if (s == 0)
        return 0;
    self = vgiThreadSelf();
    vgiMutexLock(s->lock);
    if (s->threads == 0) {
        vgiMutexUnlock(s->lock);
        return hgeglThreadCreate(s, self);
    }
    if (s->threads->id == 0) {
        s->threads->id = self;
        t = s->threads;
        vgiMutexUnlock(s->lock);
        return t;
    }
    for (t = s->threads; t != 0; t = t->next) {
        if (vgiThreadEqual(t->id, self)) {
            vgiMutexUnlock(s->lock);
            return t;
        }
    }
    vgiMutexUnlock(s->lock);
    return hgeglThreadCreate(s, self);
}

HGEGLThread *hgeglFindThread(void)
{
    HGEGLState *s = hgeglGetState();
    int self = vgiThreadSelf();
    HGEGLThread *t;

    if (s == 0)
        return 0;
    if (s->lock == 0 && ((s = hgeglGetState()) == 0 || s->lock == 0))
        return 0;
    vgiMutexLock(s->lock);
    for (t = s->threads; t != 0; t = t->next) {
        if (vgiThreadEqual(t->id, self)) {
            vgiMutexUnlock(s->lock);
            return t;
        }
    }
    vgiMutexUnlock(s->lock);
    return 0;
}

HGEGLThread *hgeglThreadCreate(HGEGLState *s, int id)
{
    HGEGLThread *t = vgiAllocTagged(hgeglTag(), sizeof *t);

    if (t == 0) {
        hgeglSetError(EGL_BAD_ALLOC, hgeglGetThread());
        return 0;
    }
    memset(t, 0, sizeof *t);
    hgeglRefInit(&t->ref);
    t->id = id;
    t->error = EGL_SUCCESS;
    t->api = hgeglHasAPI(2, s) || hgeglHasAPI(0, s) ? EGL_OPENGL_ES_API : EGL_NONE;
    t->state = s;
    hgeglThreadAdd(s, t);
    return t;
}

void hgeglThreadAdd(HGEGLState *s, HGEGLThread *t)
{
    hgeglRefInc(&s->lock->ref);
    vgiMutexLock(s->lock);
    t->next = s->threads;
    t->prev = 0;
    t->state = s;
    if (s->threads != 0)
        s->threads->prev = t;
    s->threads = t;
    vgiMutexUnlock(s->lock);
}

void hgeglThreadRemove(HGEGLState *s, HGEGLThread *t)
{
    HGEGLLock *l = s->lock;

    vgiMutexLock(l);
    hgeglRefDec(&l->ref);
    if (t->prev != 0)
        t->prev->next = t->next;
    else
        s->threads = t->next;
    if (t->next != 0)
        t->next->prev = t->prev;
    vgiMutexUnlock(l);
}

void hgeglThreadDestroy(HGEGLState *s, HGEGLThread *t)
{
    hgeglThreadRemove(s, t);
    vgiFreeTagged(hgeglTag(), t);
    hgeglThreadExit();
}

void hgeglLockFree(HGEGLLock *l)
{
    vgiMutexDestroy(l);
    vgiFreeTagged(hgeglTag(), l);
}

void hgeglLockRelease(HGEGLLock *l)
{
    int k = hgeglRefKill(&l->ref);

    vgiMutexUnlock(l);
    if (k)
        hgeglLockFree(l);
}

int hgeglLockUnlock(HGEGLLock *l)
{
    int k = hgeglRefDec(&l->ref);

    vgiMutexUnlock(l);
    if (k)
        hgeglLockFree(l);
    return k;
}

void hgeglUnlockAll(HGEGLContext *c, HGEGLSurface *draw, HGEGLSurface *read)
{
    if (c != 0 && c->lock != 0)
        hgeglLockUnlock(c->lock);
    if (draw != 0 && draw->lock != 0)
        hgeglLockUnlock(draw->lock);
    if (read != 0 && read->lock != 0 && read != draw)
        hgeglLockUnlock(read->lock);
}

HGEGLDisplay *hgeglGetDisplay(EGLDisplay dpy, HGEGLState *s)
{
    HGEGLDisplay *d;

    if (s == 0 || dpy == 0)
        return 0;
    vgiMutexLock(s->displayLock);
    for (d = s->displays; d != 0; d = d->next) {
        if (d->handle == dpy) {
            vgiMutexUnlock(s->displayLock);
            return d;
        }
    }
    vgiMutexUnlock(s->displayLock);
    return 0;
}

HGEGLSurface *hgeglFindSurface(HGEGLDisplay *d, EGLSurface surface)
{
    HGEGLSurface *sf;
    HGEGLLock *l;

    if (d != 0 && d->surfaceLock != 0) {
        vgiMutexLock(d->surfaceLock);
        for (sf = d->surfaces; sf != 0; sf = sf->next) {
            if (sf->handle == surface) {
                l = sf->lock;
                vgiMutexUnlock(d->surfaceLock);
                vgiMutexLock(l);
                if (l->ref.dead) {
                    hgeglLockUnlock(l);
                    return 0;
                }
                hgeglRefInc(&l->ref);
                return sf;
            }
        }
        vgiMutexUnlock(d->surfaceLock);
    }
    return 0;
}

HGEGLContext *hgeglFindContext(HGEGLDisplay *d, EGLContext ctx)
{
    HGEGLContext *c;
    HGEGLLock *l;

    if (d != 0 && d->contextLock != 0) {
        vgiMutexLock(d->contextLock);
        for (c = d->contexts; c != 0; c = c->next) {
            if (c->handle == ctx) {
                l = c->lock;
                vgiMutexUnlock(d->contextLock);
                vgiMutexLock(l);
                if (l->ref.dead) {
                    hgeglLockUnlock(l);
                    return 0;
                }
                hgeglRefInc(&l->ref);
                return c;
            }
        }
        vgiMutexUnlock(d->contextLock);
    }
    return 0;
}

void hgeglSurfaceAdd(HGEGLDisplay *d, HGEGLSurface *sf)
{
    sf->display = d;
    sf->handle = (EGLSurface)++d->surfaceSerial;
    sf->next = d->surfaces;
    sf->prev = 0;
    if (d->surfaces != 0)
        d->surfaces->prev = sf;
    d->surfaces = sf;
    hgeglRefInc(&d->surfaceLock->ref);
}

void hgeglSurfaceUnlink(HGEGLDisplay *d, HGEGLSurface *sf)
{
    if (sf->prev != 0)
        sf->prev->next = sf->next;
    else
        d->surfaces = sf->next;
    if (sf->next != 0)
        sf->next->prev = sf->prev;
    hgeglRefDec(&d->surfaceLock->ref);
}

void hgeglContextAdd(HGEGLDisplay *d, HGEGLContext *c)
{
    c->display = d;
    c->handle = (EGLContext)++d->contextSerial;
    c->next = d->contexts;
    c->prev = 0;
    if (d->contexts != 0)
        d->contexts->prev = c;
    d->contexts = c;
    hgeglRefInc(&d->contextLock->ref);
}

void hgeglContextUnlink(HGEGLDisplay *d, HGEGLContext *c)
{
    if (c->prev != 0)
        c->prev->next = c->next;
    else
        d->contexts = c->next;
    if (c->next != 0)
        c->next->prev = c->prev;
    hgeglRefDec(&d->contextLock->ref);
}

static __inline__ void hgeglSurfaceUnbind(HGEGLSurface *sf, HGEGLState *const s)
{
    if (sf->image != 0) {
        if (sf->image->kind == 1)
            s->gles1->unbind(sf->image->handle, sf->unk64, sf->window);
        if (sf->image->kind == 2)
            s->gles2->unbind(sf->image->handle, sf->unk64, sf->window);
    }
    sf->image = 0;
}

static __inline__ void hgeglSurfaceReleaseVG(HGEGLSurface *sf, HGEGLState *s)
{
    if (sf->vgImage != 0 && s->vg != 0) {
        register void (*f)(int, void *) __asm__("r0") = s->vg->release;

        f(0, sf->vgImage);
        sf->buffer = 0;
    }
    sf->unk5c = 0;
}

void hgeglSurfaceRemove(HGEGLSurface *sf, HGEGLState *const s)
{
    hgeglSurfaceUnlink(sf->display, sf);
    switch (sf->type) {
    case 0:
        hgeglWindowRelease(sf);
        break;
    case 2:
        hgeglPixmapRelease(sf);
        break;
    default:
        hgeglSurfaceUnbind(sf, s);
        hgeglSurfaceReleaseVG(sf, s);
        if (sf->flags.owner != 0)
            sf->buffer = 0;
        if (sf->buffer != 0)
            vgiFreeTagged(hgeglTag(), sf->buffer);
        break;
    }
    if (sf->unk2c != 0)
        vgiFreeTagged(hgeglTag(), sf->unk2c);
    if (sf->unk30 != 0)
        vgiFreeTagged(hgeglTag(), sf->unk30);
    if (sf->unk34 != 0)
        vgiFreeTagged(hgeglTag(), sf->unk34);
    vgiFreeTagged(hgeglTag(), sf);
}

int hgeglDisplayInit(HGEGLDisplay *d)
{
    int ok;

    if (d == 0)
        return 0;
    if (d->surfaceLock == 0) {
        d->surfaceLock = vgiAllocTagged(hgeglTag(), sizeof *d->surfaceLock);
        if (d->surfaceLock == 0)
            return 0;
        memset(d->surfaceLock, 0, sizeof *d->surfaceLock);
        hgeglRefInit(&d->surfaceLock->ref);
        ok = vgiMutexInit(d->surfaceLock);
        if (!ok) {
            vgiFreeTagged(hgeglTag(), d->surfaceLock);
            d->surfaceLock = 0;
            return 0;
        }
    } else if (d->surfaceLock->ref.dead)
        d->surfaceLock->ref.dead = 0;
    if (d->contextLock == 0) {
        d->contextLock = vgiAllocTagged(hgeglTag(), sizeof *d->contextLock);
        if (d->contextLock == 0) {
            vgiMutexDestroy(d->surfaceLock);
            vgiFreeTagged(hgeglTag(), d->surfaceLock);
            d->surfaceLock = 0;
            return 0;
        }
        memset(d->contextLock, 0, sizeof *d->contextLock);
        hgeglRefInit(&d->contextLock->ref);
        ok = vgiMutexInit(d->contextLock);
        if (!ok) {
            vgiMutexDestroy(d->surfaceLock);
            vgiFreeTagged(hgeglTag(), d->surfaceLock);
            d->surfaceLock = 0;
            vgiFreeTagged(hgeglTag(), d->contextLock);
            d->contextLock = 0;
            return 0;
        }
    } else if (d->contextLock->ref.dead)
        d->contextLock->ref.dead = 0;
    ok = hgeglDisplayOpen(d);
    if (!ok) {
        vgiMutexDestroy(d->contextLock);
        vgiMutexDestroy(d->surfaceLock);
        vgiFreeTagged(hgeglTag(), d->surfaceLock);
        d->surfaceLock = 0;
        vgiFreeTagged(hgeglTag(), d->contextLock);
        d->contextLock = 0;
        return 0;
    }
    d->initialized = 1;
    return 1;
}

void hgeglStateRelease(HGEGLState *s)
{
    if (s->vg != 0)
        vgiFreeTagged(hgeglTag(), s->vg);
    s->vg = 0;
    if (s->gles1 != 0)
        vgiFreeTagged(hgeglTag(), s->gles1);
    s->gles1 = 0;
    if (s->gles2 != 0)
        vgiFreeTagged(hgeglTag(), s->gles2);
    s->gles2 = 0;
    hgeglStateFree();
}

void hgeglSurfaceRelease(HGEGLSurface *sf)
{
    HGEGLLock *l;
    HGEGLDisplay *d;
    HGEGLLock *dl;

    if (sf == 0)
        return;
    l = sf->lock;
    if (!hgeglRefDec(&sf->ref))
        return;
    d = sf->display;
    dl = d->surfaceLock;
    hgeglRefInc(&dl->ref);
    vgiMutexLock(dl);
    hgeglSurfaceRemove(sf, hgeglGetState());
    hgeglRefKill(&l->ref);
    if (hgeglLockUnlock(dl))
        d->surfaceLock = 0;
}

int hgeglSurfaceFlush(HGEGLSurface *sf, HGEGLThread *t, HGEGLState *s)
{
    int r = 1;

    if (sf == t->draw && t->context2 != 0) {
        if (t->context2->kind == 1)
            s->gles1->finish();
        else if (t->context2->kind == 2)
            s->gles2->finish();
    }
    if (sf == t->read)
        r = s->vg->flush(t->context->vgContext);
    return r;
}

static __inline__ int hgeglIs(int a, int b)
{
    return a == b;
}

int hgeglValidAPI(int api)
{
    return hgeglIs(api, EGL_OPENGL_ES_API) | hgeglIs(api, EGL_OPENVG_API);
}

int hgeglValidVersion(int api, int version)
{
    if (api == EGL_OPENVG_API && version == 1)
        return 1;
    if (api == EGL_OPENGL_ES_API && (unsigned)(version - 1) <= 1)
        return 1;
    return 0;
}

int hgeglHasAPI(int which, HGEGLState *s)
{
    int r;

    switch (which) {
    case 0:
        r = s->missing;
        break;
    case 2:
        r = s->missing >> 2;
        break;
    default:
        r = s->missing >> 1;
        break;
    }
    return (r ^ 1) & 1;
}

void *hgeglContextCreateNative(HGEGLContext *share, HGEGLContext *first, int api, HGEGLState *s, int version)
{
    HGEGLFuncs *f;
    void *r = 0;

    switch (api) {
    case EGL_OPENGL_ES_API:
        f = 0;
        if (*(volatile int *)&version == 1) {
            if (s->gles1 == 0)
                hgeglLoadGLES(s, 0);
            f = s->gles1;
        } else if (*(volatile int *)&version == 2) {
            if (s->gles2 == 0)
                hgeglLoadGLES(s, 2);
            f = s->gles2;
        }
        if (f == 0)
            return 0;
        r = f->create(share != 0 ? share->native : 0, first != 0 ? first->native : 0, hgeglTag());
        break;
    case EGL_OPENVG_API:
        if (s->vg == 0) {
            hgeglLoadVG(s, 0);
            if (s->vg == 0)
                return 0;
        }
        r = s->vg->create(share != 0 ? share->vgContext : 0);
        break;
    default:
        return r;
    }
    if (r == 0)
        return 0;
    return r;
}

void hgeglContextInit(HGEGLContext *c, void *native, int api, int kind)
{
    c->native = 0;
    c->vgContext = 0;
    c->kind = kind;
    switch (api) {
    case EGL_OPENGL_ES_API:
        c->native = native;
        break;
    case EGL_OPENVG_API:
        c->vgContext = native;
        break;
    }
}

int hgeglConfigMaxSize(EGLConfig config, HGEGLState *s)
{
    int max = 0;
    int w = 2048;
    int h = 2048;
    int attrs[29];

    __asm__ ("" : : "r" (w));
    hgeglConfigGet(attrs, config, s);
    switch (attrs[26]) {
    case 1:
    case 2:
    case 4:
    case 5:
        max = h;
        break;
    case 3:
    case 6:
    case 7:
        max = h;
        if (max > w)
            max = w;
        break;
    }
    return max;
}

typedef struct HGEGLConfigDesc {
    int bytes;
    unsigned char r, g, b, a;
    unsigned char unk08, unk09, unk0a, unk0b;
    int conformant;
    int surfaceFlags;
} HGEGLConfigDesc;

typedef struct HGEGLConfigAttrs {
    int a[29];
} HGEGLConfigAttrs;

extern const HGEGLConfigDesc hgeglColorConfigs[] __asm__("d_00048b3c") __attribute__((visibility("hidden")));
extern const unsigned char hgeglDepthTable[] __asm__("d_00048c2c") __attribute__((visibility("hidden")));
extern const unsigned char hgeglStencilTable[] __asm__("d_00048c30") __attribute__((visibility("hidden")));
extern const unsigned char hgeglMaskTable[] __asm__("d_00048c34") __attribute__((visibility("hidden")));
extern const HGEGLConfigAttrs hgeglDefaultAttrs __asm__("d_00048c38") __attribute__((visibility("hidden")));
extern void hgeglConfigPatch(int *attrs, HGEGLState *s) __asm__("FUN_000250d0");

static __inline__ void hgeglDecodeConfig(int *idx, int id)
{
    int n = id - 1;
    idx[0] = n / 16;
    n -= idx[0] * 16;
    idx[1] = n / 4;
    n -= idx[1] * 4;
    idx[2] = n / 2;
    n -= idx[2] * 2;
    idx[3] = n;
}

void hgeglConfigGet(int *attrs, EGLConfig config, HGEGLState *s)
{
    int idx[4];
    const HGEGLConfigDesc *cfg;
    unsigned char depth, stencil;

    if (s == 0)
        s = hgeglGetState();
    *(HGEGLConfigAttrs *)attrs = hgeglDefaultAttrs;
    hgeglDecodeConfig(idx, (int)config);
    cfg = &hgeglColorConfigs[idx[0]];
    depth = hgeglDepthTable[idx[1]];
    stencil = hgeglStencilTable[idx[2]];

    attrs[6] = (int)config;
    attrs[4] = cfg->r;
    attrs[3] = cfg->g;
    attrs[2] = cfg->b;
    attrs[1] = cfg->a;
    attrs[0] = cfg->bytes << 3;
    attrs[7] = depth * 8;
    attrs[14] = stencil * 8;
    attrs[20] = cfg->unk08;
    attrs[21] = cfg->unk09;
    attrs[24] = cfg->unk0a;
    attrs[25] = cfg->unk0a ? 0x308f : 0x308e;
    attrs[26] = cfg->unk0b;
    attrs[28] = cfg->conformant;
    attrs[27] = hgeglMaskTable[idx[3]] * 8;
    if (attrs[27] == 0) {
        attrs[26] &= ~2;
        attrs[28] &= ~2;
    }
    hgeglConfigPatch(attrs, s);
    if (s == 0 || (s->missing & 1))
        attrs[26] &= ~1;
    if (s == 0 || (s->missing & 4))
        attrs[26] &= ~4;
    if (s == 0 || (s->missing & 2))
        attrs[26] &= ~2;
    attrs[28] &= attrs[26];
    if (attrs[27] != 0)
        attrs[15] |= cfg->surfaceFlags;
}

int hgeglConfigValid(EGLConfig config, HGEGLState *s)
{
    int attrs[29];

    if (hgeglInRange((int)config, 1, 192)) {
        hgeglConfigGet(attrs, config, s);
        if (attrs[7] != 0 || attrs[14] != 0) {
            if ((attrs[26] & 5) == 0)
                return 0;
        }
        if (attrs[27] != 0) {
            if ((attrs[26] & 2) == 0)
                return 0;
        }
        if (attrs[15] != 0 && attrs[26] != 0)
            return 1;
    }
    return 0;
}

int hgeglContextMatches(void *a, HGEGLContext *c, int api, int version)
{
    if (a == 0)
        return c == 0;
    if (c == 0)
        return 0;
    if (!hgeglValidVersion(api, version))
        return 0;
    if (api == EGL_OPENGL_ES_API && c->native != 0 && c->vgContext == 0)
        return version == c->kind;
    if (api == EGL_OPENVG_API && c->native == 0 && c->vgContext != 0)
        return 1;
    return 0;
}

int hgeglConfigCount(void)
{
    return 192;
}

int hgeglAttribIndex(int attribute)
{
    int i = -1;

    switch (attribute) {
    case 0x3020:
        i = 0;
        break;
    case 0x3021:
        i = 1;
        break;
    case 0x3022:
        i = 2;
        break;
    case 0x3023:
        i = 3;
        break;
    case 0x3024:
        i = 4;
        break;
    case 0x3027:
        i = 5;
        break;
    case 0x3028:
        i = 6;
        break;
    case 0x3025:
        i = 7;
        break;
    case 0x3029:
        i = 8;
        break;
    case 0x302d:
        i = 9;
        break;
    case 0x302f:
        i = 10;
        break;
    case 0x302e:
        i = 11;
        break;
    case 0x3032:
        i = 12;
        break;
    case 0x3031:
        i = 13;
        break;
    case 0x3026:
        i = 14;
        break;
    case 0x3033:
        i = 15;
        break;
    case 0x3034:
        i = 16;
        break;
    case 0x3037:
        i = 17;
        break;
    case 0x3036:
        i = 18;
        break;
    case 0x3035:
        i = 19;
        break;
    case 0x3039:
        i = 20;
        break;
    case 0x303a:
        i = 21;
        break;
    case 0x303c:
        i = 23;
        break;
    case 0x303b:
        i = 22;
        break;
    case 0x303d:
        i = 24;
        break;
    case 0x303f:
        i = 25;
        break;
    case 0x3040:
        i = 26;
        break;
    case 0x303e:
        i = 27;
        break;
    case 0x3042:
        i = 28;
        break;
    }
    return i;
}
