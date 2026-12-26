#include <string.h>
#include "a2dg.h"
#include "hgegl.h"

typedef struct HGTarget {
    int unk00[6];
    int width;
    int height;
    int unk20[7];
    unsigned flags;
    int unk40[13];
    void *buffer;
    int unk78;
    unsigned format;
} HGTarget;

typedef struct HGSurface {
    EGLSurface surface;
    EGLConfig config;
    HGTarget *target;
    void *buffer;
    int width;
    int height;
} HGSurface;

typedef struct HGVGState {
    int matrixMode;
    int fillRule;
    int imageQuality;
    int renderingQuality;
    int blendMode;
    int imageMode;
    int numScissorRects;
    int scissorRects[4];
    float lineWidth;
    int capStyle;
    int joinStyle;
    float miterLimit;
    int dashCount;
    float *dashPattern;
    float dashPhase;
    float tileFillColor[4];
    float clearColor[4];
    int masking;
    int scissoring;
    int pixelLayout;
    int filterFormatLinear;
    int filterFormatPremultiplied;
    int filterChannelMask;
    VGPaint fillPaint;
    VGPaint strokePaint;
} HGVGState;

typedef struct HGTargetManager {
    HGSurface *current;
    HGSurface *pbuffer;
    EGLDisplay display;
    EGLContext context;
    HGSurface *surfaces[10];
    unsigned stamps[10];
    unsigned clock;
    unsigned flags;
    HGVGState *state;
    void *ctx;
} HGTargetManager;

static int pbufferAttribs[] = { EGL_WIDTH, 1, EGL_HEIGHT, 1, EGL_NONE };

void hgTargetManagerDestroy(HGTargetManager *tm);
static void hgTargetManagerDestroySurface(HGTargetManager *tm, HGSurface *s);
static HGSurface *hgTargetManagerCreatePbuffer(HGTargetManager *tm);
static int hgTargetManagerMakeCurrent(HGTargetManager *tm, HGSurface *s);

static EGLConfig hgTargetManagerBetterConfig(EGLConfig a, EGLConfig b, EGLDisplay dpy)
{
    int typeB;
    int typeA;
    int v;
    int colorB;
    int colorA;
    int sizeA;
    int sizeB;

    if (!hgEglGetConfigAttrib(dpy, b, EGL_COLOR_BUFFER_TYPE, &typeB))
        return a;
    if (!hgEglGetConfigAttrib(dpy, a, EGL_COLOR_BUFFER_TYPE, &typeA))
        return b;
    if (typeA == EGL_RGB_BUFFER && typeB != typeA)
        return a;
    if (typeB == EGL_RGB_BUFFER && typeA != typeB)
        return b;
    sizeA = 0;
    sizeB = 0;
    v = 0;
    if (!hgEglGetConfigAttrib(dpy, b, EGL_RED_SIZE, &v))
        return a;
    sizeB += v;
    if (!hgEglGetConfigAttrib(dpy, b, EGL_GREEN_SIZE, &v))
        return a;
    sizeB += v;
    if (!hgEglGetConfigAttrib(dpy, b, EGL_BLUE_SIZE, &v))
        return a;
    sizeB += v;
    if (!hgEglGetConfigAttrib(dpy, b, EGL_LUMINANCE_SIZE, &v))
        return a;
    sizeB += v;
    colorB = sizeB;
    if (!hgEglGetConfigAttrib(dpy, b, EGL_ALPHA_SIZE, &v))
        return a;
    sizeB += v;
    if (!hgEglGetConfigAttrib(dpy, a, EGL_RED_SIZE, &v))
        return b;
    sizeA += v;
    if (!hgEglGetConfigAttrib(dpy, a, EGL_GREEN_SIZE, &v))
        return b;
    sizeA += v;
    if (!hgEglGetConfigAttrib(dpy, a, EGL_BLUE_SIZE, &v))
        return b;
    sizeA += v;
    if (!hgEglGetConfigAttrib(dpy, a, EGL_LUMINANCE_SIZE, &v))
        return b;
    sizeA += v;
    colorA = sizeA;
    if (!hgEglGetConfigAttrib(dpy, a, EGL_ALPHA_SIZE, &v))
        return b;
    sizeA += v;
    if (sizeA > sizeB || colorA > colorB)
        return b;
    return a;
}

static int hgTargetManagerChooseConfig(const int *attribs, EGLConfig *out, EGLDisplay dpy)
{
    int n;
    EGLConfig *configs;
    int i;

    if (attribs == 0 || out == 0)
        return 0;
    hgEglGetConfigs(dpy, 0, 0, &n);
    if (hgEglGetError() != EGL_SUCCESS || n <= 0)
        return 0;
    configs = __builtin_alloca(n * sizeof(EGLConfig));
    i = *(volatile int *)&n;
    hgEglChooseConfig(dpy, attribs, configs, i, &n);
    if (hgEglGetError() != EGL_SUCCESS || n <= 0)
        return 0;
    *out = configs[0];
    for (i = 1; i < n; i++)
        *out = hgTargetManagerBetterConfig(*out, configs[i], dpy);
    return 1;
}

HGTargetManager *hgTargetManagerCreate(void *ctx)
{
    HGTargetManager *tm = hgAlloc(ctx, sizeof(HGTargetManager), 0, 0, 0);
    int ok = 1;
    int major;
    int minor;
    int i;

    if (tm != 0) {
        memset(tm, 0, sizeof(HGTargetManager));
        tm->flags &= ~1;
        tm->ctx = ctx;
        tm->clock = 0;
        for (i = 0; i < 10; i++) {
            tm->surfaces[i] = 0;
            tm->stamps[i] = tm->clock - 1;
        }
    }
    if (tm != 0 && ok) {
        tm->display = hgEglGetDisplay(0);
        hgEglInitialize(tm->display, &major, &minor);
        hgEglBindAPI(EGL_OPENVG_API);
        if (hgEglGetError() != EGL_SUCCESS)
            ok = 0;
        else {
            tm->pbuffer = hgTargetManagerCreatePbuffer(tm);
            if (tm->pbuffer == 0)
                ok = 0;
            else
                ok = hgTargetManagerMakeCurrent(tm, tm->pbuffer) == 0;
        }
    }
    if (ok) {
        tm->state = hgAlloc(ctx, sizeof(HGVGState), 0, 0, 0);
        if (tm->state == 0)
            ok = 0;
        else {
            tm->state->dashPattern = hgAlloc(ctx, vgGeti(VG_MAX_DASH_COUNT) * 4, 0, 0, 0);
            if (tm->state->dashPattern == 0)
                ok = 0;
        }
    }
    if (!ok && tm != 0) {
        hgTargetManagerDestroy(tm);
        tm = 0;
    }
    return tm;
}

void hgTargetManagerDestroy(HGTargetManager *tm)
{
    void *ctx = tm->ctx;
    int i;

    if (tm->pbuffer != 0)
        hgTargetManagerMakeCurrent(tm, tm->pbuffer);
    hgEglMakeCurrent(tm->display, 0, 0, 0);
    hgEglDestroyContext(tm->display, tm->context);
    hgEglTerminate(tm->display);
    for (i = 0; i < 10; i++)
        hgTargetManagerDestroySurface(tm, tm->surfaces[i]);
    hgTargetManagerDestroySurface(tm, tm->pbuffer);
    hgEglReleaseThread();
    if (tm->state != 0) {
        if (tm->state->dashPattern != 0)
            hgFree(ctx, tm->state->dashPattern);
        hgFree(ctx, tm->state);
    }
    hgFree(ctx, tm);
}

static void hgTargetManagerDestroySurface(HGTargetManager *tm, HGSurface *s)
{
    if (s != 0) {
        hgEglDestroySurface(tm->display, s->surface);
        hgFree(tm->ctx, s);
    }
}

static HGSurface *hgTargetManagerCreatePbuffer(HGTargetManager *tm)
{
    int attribs[15];
    int *a;
    HGSurface *s = hgAlloc(tm->ctx, sizeof(HGSurface), 0, 0, 0);

    a = attribs;
    *a++ = EGL_SURFACE_TYPE;
    *a++ = EGL_PBUFFER_BIT;
    *a++ = EGL_RENDERABLE_TYPE;
    *a++ = EGL_OPENVG_BIT;
    *a++ = EGL_RED_SIZE;
    *a++ = 1;
    *a++ = EGL_GREEN_SIZE;
    *a++ = 1;
    *a++ = EGL_BLUE_SIZE;
    *a++ = 1;
    *a++ = EGL_ALPHA_SIZE;
    *a++ = 1;
    *a++ = EGL_LUMINANCE_SIZE;
    *a++ = 0;
    *a = EGL_NONE;
    if (!hgTargetManagerChooseConfig(attribs, &s->config, tm->display)) {
        hgFree(tm->ctx, s);
        return 0;
    }
    s->surface = hgEglCreatePbufferSurface(tm->display, s->config, pbufferAttribs);
    if (s->surface == 0) {
        hgFree(tm->ctx, s);
        return 0;
    }
    s->width = 1;
    s->height = 1;
    s->target = 0;
    s->buffer = 0;
    return s;
}

static __inline__ int hgTargetBytesPerPixel(unsigned format)
{
    switch (format) {
    case 1:
    case 2:
        return 4;
    case 3:
        return 1;
    }
    return 0;
}

static HGSurface *hgTargetManagerCreateSurface(HGTargetManager *tm, HGTarget *t)
{
    int config[17];
    int attribs[17];
    int *a;
    int *p;
    int r;
    int g;
    int b;
    int al;
    int l;
    HGSurface *s = hgAlloc(tm->ctx, sizeof(HGSurface), 0, 0, 0);

    if (s == 0)
        return 0;
    switch (t->format) {
    case 2:
        r = 8;
        g = 8;
        b = 8;
        al = 0;
        l = 0;
        break;
    case 1:
        r = 8;
        g = 8;
        b = 8;
        al = 8;
        l = 0;
        break;
    case 3:
        r = 0;
        g = 0;
        b = 0;
        al = 0;
        l = 8;
        break;
    default:
        return 0;
    }
    a = config;
    *a++ = EGL_SURFACE_TYPE;
    *a++ = EGL_PBUFFER_BIT;
    *a++ = EGL_RENDERABLE_TYPE;
    *a++ = EGL_OPENVG_BIT;
    *a++ = EGL_RED_SIZE;
    *a++ = r;
    *a++ = EGL_GREEN_SIZE;
    *a++ = g;
    *a++ = EGL_BLUE_SIZE;
    *a++ = b;
    *a++ = EGL_ALPHA_SIZE;
    *a++ = al;
    *a++ = EGL_LUMINANCE_SIZE;
    *a++ = l;
    if (t->format == 3) {
        *a++ = EGL_COLOR_BUFFER_TYPE;
        *a++ = EGL_LUMINANCE_BUFFER;
    } else {
        *a++ = EGL_COLOR_BUFFER_TYPE;
        *a++ = EGL_RGB_BUFFER;
    }
    *a = EGL_NONE;
    if (!hgTargetManagerChooseConfig(config, &s->config, tm->display)) {
        hgFree(tm->ctx, s);
        return 0;
    }
    p = attribs;
    *p++ = EGL_VG_ALPHA_FORMAT;
    *p++ = EGL_VG_ALPHA_FORMAT_NONPRE;
    *p++ = EGL_WIDTH;
    *p++ = t->width;
    *p++ = EGL_HEIGHT;
    *p++ = t->height;
    *p++ = EGL_IMAGE_STRIDE_HG;
    *p++ = t->width * hgTargetBytesPerPixel(t->format);
    if (t->format == 3) {
        *p++ = EGL_IMAGE_SHIFT_R_HG;
        *p++ = 0;
        *p++ = EGL_IMAGE_SHIFT_A_HG;
        *p++ = 0;
        *p++ = EGL_IMAGE_SHIFT_B_HG;
        *p++ = 0;
        *p++ = EGL_IMAGE_SHIFT_G_HG;
        *p++ = 0;
    } else {
        *p++ = EGL_IMAGE_SHIFT_R_HG;
        *p++ = 24;
        *p++ = EGL_IMAGE_SHIFT_A_HG;
        *p++ = 16;
        *p++ = EGL_IMAGE_SHIFT_B_HG;
        *p++ = 8;
        *p++ = EGL_IMAGE_SHIFT_G_HG;
        *p++ = 0;
    }
    *p = EGL_NONE;
    s->surface = hgEglCreateImageSurfaceHG(tm->display, t->buffer, s->config, attribs);
    if (s->surface == 0) {
        hgFree(tm->ctx, s);
        return 0;
    }
    s->width = t->width;
    s->height = t->height;
    s->target = t;
    s->buffer = t->buffer;
    return s;
}

static void hgTargetManagerSaveState(HGVGState *st)
{
    st->matrixMode = vgGeti(VG_MATRIX_MODE);
    st->fillRule = vgGeti(VG_FILL_RULE);
    st->imageQuality = vgGeti(VG_IMAGE_QUALITY);
    st->renderingQuality = vgGeti(VG_RENDERING_QUALITY);
    st->blendMode = vgGeti(VG_BLEND_MODE);
    st->imageMode = vgGeti(VG_IMAGE_MODE);
    st->numScissorRects = vgGetVectorSize(VG_SCISSOR_RECTS);
    if (st->numScissorRects != 0)
        vgGetiv(VG_SCISSOR_RECTS, st->numScissorRects, st->scissorRects);
    st->lineWidth = vgGetf(VG_STROKE_LINE_WIDTH);
    st->capStyle = vgGeti(VG_STROKE_CAP_STYLE);
    st->joinStyle = vgGeti(VG_STROKE_JOIN_STYLE);
    st->miterLimit = vgGetf(VG_STROKE_MITER_LIMIT);
    st->dashCount = vgGetVectorSize(VG_STROKE_DASH_PATTERN);
    if (st->dashCount > 0)
        vgGetfv(VG_STROKE_DASH_PATTERN, st->dashCount, st->dashPattern);
    st->dashPhase = vgGetf(VG_STROKE_DASH_PHASE);
    vgGetfv(VG_TILE_FILL_COLOR, 4, st->tileFillColor);
    vgGetfv(VG_CLEAR_COLOR, 4, st->clearColor);
    st->masking = vgGeti(VG_MASKING);
    st->scissoring = vgGeti(VG_SCISSORING);
    st->pixelLayout = vgGeti(VG_PIXEL_LAYOUT);
    st->filterFormatLinear = vgGeti(VG_FILTER_FORMAT_LINEAR);
    st->filterFormatPremultiplied = vgGeti(VG_FILTER_FORMAT_PREMULTIPLIED);
    st->filterChannelMask = vgGeti(VG_FILTER_CHANNEL_MASK);
    st->fillPaint = vgGetPaint(VG_FILL_PATH);
    st->strokePaint = vgGetPaint(VG_STROKE_PATH);
}

static void hgTargetManagerRestoreState(HGVGState *st)
{
    vgSeti(VG_MATRIX_MODE, st->matrixMode);
    vgSeti(VG_FILL_RULE, st->fillRule);
    vgSeti(VG_IMAGE_QUALITY, st->imageQuality);
    vgSeti(VG_RENDERING_QUALITY, st->renderingQuality);
    vgSeti(VG_BLEND_MODE, st->blendMode);
    vgSeti(VG_IMAGE_MODE, st->imageMode);
    if (st->numScissorRects != 0)
        vgSetiv(VG_SCISSOR_RECTS, st->numScissorRects, st->scissorRects);
    vgSetf(VG_STROKE_LINE_WIDTH, st->lineWidth);
    vgSeti(VG_STROKE_CAP_STYLE, st->capStyle);
    vgSeti(VG_STROKE_JOIN_STYLE, st->joinStyle);
    vgSetf(VG_STROKE_MITER_LIMIT, st->miterLimit);
    if (st->dashCount > 0)
        vgSetfv(VG_STROKE_DASH_PATTERN, st->dashCount, st->dashPattern);
    vgSetf(VG_STROKE_DASH_PHASE, st->dashPhase);
    vgSetfv(VG_TILE_FILL_COLOR, 4, st->tileFillColor);
    vgSetfv(VG_CLEAR_COLOR, 4, st->clearColor);
    vgSeti(VG_MASKING, st->masking);
    vgSeti(VG_SCISSORING, st->scissoring);
    vgSeti(VG_PIXEL_LAYOUT, st->pixelLayout);
    vgSeti(VG_FILTER_FORMAT_LINEAR, st->filterFormatLinear);
    vgSeti(VG_FILTER_FORMAT_PREMULTIPLIED, st->filterFormatPremultiplied);
    vgSeti(VG_FILTER_CHANNEL_MASK, st->filterChannelMask);
    vgSetPaint(st->fillPaint, VG_FILL_PATH);
    vgSetPaint(st->strokePaint, VG_STROKE_PATH);
}

static int hgTargetManagerMakeCurrent(HGTargetManager *tm, HGSurface *s)
{
    int restore;
    EGLContext old;
    int e;

    if (s == 0)
        return -2;
    hgEglWaitNative(EGL_CORE_NATIVE_ENGINE);
    if (s != tm->current) {
        restore = 0;
        if (tm->current == 0) {
            tm->context = hgEglCreateContext(tm->display, s->config, 0, 0);
            e = hgEglGetError();
            if (e != EGL_SUCCESS)
                return e == EGL_BAD_ALLOC ? -3 : -4;
        } else if (tm->current->config != s->config) {
            old = tm->context;
            hgTargetManagerSaveState(tm->state);
            restore = 1;
            tm->context = hgEglCreateContext(tm->display, s->config, old, 0);
            e = hgEglGetError();
            if (e != EGL_SUCCESS) {
                tm->context = old;
                return e == EGL_BAD_ALLOC ? -3 : -4;
            }
            hgEglMakeCurrent(tm->display, 0, 0, 0);
            hgEglDestroyContext(tm->display, old);
        }
        hgEglMakeCurrent(tm->display, s->surface, s->surface, tm->context);
        e = hgEglGetError();
        if (e != EGL_SUCCESS)
            return e == EGL_BAD_ALLOC ? -3 : -4;
        tm->current = s;
        if (restore)
            hgTargetManagerRestoreState(tm->state);
    }
    return 0;
}

int hgTargetManagerRelease(HGTargetManager *tm)
{
    HGTarget *t;

    if (!(tm->flags & 1))
        return 0;
    hgEglSwapBuffers(tm->display, tm->current->surface);
    tm->flags &= ~1;
    t = tm->current->target;
    {
        register HGTarget *u __asm__("r2") = t;
        unsigned f = u->flags;
        register unsigned m __asm__("r1") = ~0x80;

        *(volatile unsigned *)&u->flags = m & f;
        u->flags |= 8;
    }
    if (vgGetError() == VG_OUT_OF_MEMORY_ERROR)
        return -3;
    return 0;
}

static __inline__ int hgTargetHasFlag(HGTarget *t, unsigned flag)
{
    return (t->flags & flag) != 0;
}

static __inline__ int hgTargetLock(HGTarget *t)
{
    if (hgTargetHasFlag(t, 0x40) && !hgTargetHasFlag(t, 0x80)) {
        t->flags |= 0x80;
        return 1;
    }
    return 0;
}

static __inline__ int hgTargetLock2(HGTarget *t)
{
    if (hgTargetHasFlag(t, 0x40)) {
        unsigned lk = 0x80;

        if (!hgTargetHasFlag(t, lk)) {
            t->flags |= lk;
            return 1;
        }
    }
    return 0;
}

static __inline__ __attribute__((always_inline)) int hgTargetManagerSlot(HGTargetManager *m, HGTarget *u)
{
    void *buffer;
    int width;
    int height;
    int best;
    register unsigned oldest __asm__("r7");
    register int nine __asm__("r6");
    HGSurface **sl;
    unsigned *stamps;
    unsigned clock;
    int i;

    buffer = u->buffer;
    width = u->width;
    height = u->height;
    best = -1;
    oldest = 0;
    sl = m->surfaces;
    stamps = m->stamps;
    clock = m->clock;
    i = 0;
    nine = 9;
    do {
        HGSurface *s = sl[i];

        if (s != 0) {
            if (s->target == u && s->buffer == buffer && s->width == width && s->height == height) {
                best = i;
                oldest = 0;
                break;
            }
            if (clock - stamps[i] > oldest) {
                oldest = clock - stamps[i];
                best = i;
            }
        } else {
            best = i;
            oldest = -1;
        }
        i++;
    } while (i <= nine);
    if (oldest != 0) {
        if (sl[best] == m->current)
            hgTargetManagerMakeCurrent(m, m->pbuffer);
        hgTargetManagerDestroySurface(m, sl[best]);
        sl[best] = 0;
        stamps[best] = clock;
    }
    m->clock++;
    return best;
}

int hgTargetManagerBind(HGTargetManager *tm, HGTarget *t)
{
    HGSurface **surfaces = tm->surfaces;
    int err = 0;
    int best = -1;

    if (!hgTargetLock2(t))
        return -1;
    best = hgTargetManagerSlot(tm, t);
    if (surfaces[best] == 0) {
        surfaces[best] = hgTargetManagerCreateSurface(tm, t);
        if (surfaces[best] == 0)
            err = -3;
    }
    if (err == 0) {
        err = hgTargetManagerMakeCurrent(tm, surfaces[best]);
        if (err == 0)
            tm->flags |= 1;
    }
    if (!(tm->flags & 1)) {
        register unsigned f __asm__("r3") = t->flags;
        register unsigned m __asm__("r1") = ~0x80;

        m &= f;
        *(volatile unsigned *)&t->flags = m;
        t->flags = m | 8;
    }
    return err;
}

int hgTargetManagerHeight(HGTargetManager *tm)
{
    return tm->current->height;
}

int hgTargetManagerWidth(HGTargetManager *tm)
{
    return tm->current->width;
}
