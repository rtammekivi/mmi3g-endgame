#include <stdio.h>
#include "hwg.h"

extern void *hgfGetGL(void *p);
extern void *hgfContextCreate(void *d);
extern void hgfContextDestroy(void *d, void *c);
extern void *hgPoolCreate(HWGContextImpl *c) __asm__("FUN_0001be90");
extern void hgPoolDestroy(void *pool) __asm__("FUN_0001bef0");
extern void hgPoolPrintStats(void *pool) __asm__("FUN_0001bd50");
extern int hgPoolInit(void *pool, int a, int b, int c, int d, int e) __asm__("FUN_0001c1b4");
extern void *HWGFont_create(HWGContextImpl *c, const jchar *s, int n, int size, int style);
extern void *HWGBitmap_create(void *src);
extern int HWGBitmap_initEmpty(void *b, unsigned format, int w, int h);
extern int HWGBitmap_initFromFile(void *b, unsigned format, const char *path, int keep);
extern int HWGBitmap_initFromResource(void *b, int high, int id, int keep);
extern int HWGBitmap_initStream(void *b, unsigned format, int keep);
extern void *HWGComposite_create(void *src, int w, int h);
extern void HWGComposite_invalidate(HWGDrawable *c);
extern void *HWGTextElement_create(void *src) __asm__("FUN_0001ae68");
extern void HWGTextElement_setStringFromString(void *t, HGJString *s) __asm__("FUN_0001afd8");
extern void HWGTextElement_setStringFromArray(void *t, HGJArray *a, int off, int n) __asm__("FUN_0001b16c");
extern void HWGTextElement_setColor(void *t, int color) __asm__("FUN_0001b328");
extern void HWGTextElement_setFont(void *t, void *f) __asm__("FUN_0001b350");
extern const jchar *hgjStringChars(HGJString *s, const jchar **end);
extern char *hgjStringUTFDefault(HGJString *s);
extern void hgjStringRelease(HGJString *s);
extern int HWGPlatformSurfaceImpl_getWidth(void *s);
extern int HWGPlatformSurfaceImpl_getHeight(void *s);

int hwgFontMode = 0;

int HWGContextImpl_checkIsCurrent(HWGContextImpl *c)
{
    HWGContextImpl *cur = hwgPlatformCurrent(c->display->platform);

    if (cur != c) {
        hgError(c->ctx, 4, "Context not current");
        return 0;
    }
    return 1;
}

void HWGContextImpl_destroy(HWGContextImpl *c);

HWGContextImpl *HWGContextImpl_create(HWGDisplay *d)
{
    void *ctx = d->ctx;
    HWGContextImpl *c = hgAllocChecked(ctx, sizeof(HWGContextImpl), 0, 0, 0);

    if (c == 0)
        return 0;
    if (!hgObjectCreate(c, 3, 3, (void (*)(void *))HWGContextImpl_destroy, ctx)) {
        hgFree(ctx, c);
        return 0;
    }
    c->refs = 0;
    d->refs++;
    c->display = d;
    c->gl = 0;
    c->renderer = 0;
    c->clearColor = 0;
    c->last = 0;
    c->gl = hgfContextCreate(d->hgf);
    if (c->gl == 0) {
        hgObjectAbort(c);
        hgError(ctx, 6, "Context creation failed");
        return 0;
    }
    c->funcs = hgfGetGL(hwgPlatformGL(d->platform));
    if (c->funcs == 0) {
        hgError(ctx, 6, "No draw backend implementation available");
        return 0;
    }
    c->pool = hgPoolCreate(c);
    if (c->pool == 0) {
        hgError(ctx, 6, "Texture manager init failed");
        return 0;
    }
    return c;
}

void HWGContextImpl_destroy(HWGContextImpl *c)
{
    void *ctx = c->ctx;

    c->display->refs--;
    if (c->pool != 0)
        hgPoolDestroy(c->pool);
    if (c->renderer != 0)
        c->funcs->destroy(c->renderer);
    if (c->gl != 0)
        hgfContextDestroy(c->display->hgf, c->gl);
    hgObjectDone(c);
    hgFree(ctx, c);
}

void HWGContextImpl_printPoolStats(HWGContextImpl *c)
{
    hgPoolPrintStats(c->pool);
}

void HWGContextImpl_initBitmapPool(HWGContextImpl *c, int a, int b, int d, int e, int f)
{
    if (!hgPoolInit(c->pool, a, b, d, e, f))
        hgError(c->ctx, 6, "Pool initialization failed");
}

void *HWGContextImpl_getPlatformImpl(HWGContextImpl *c)
{
    return hwgPlatformImpl(c->display->platform);
}

void HWGContextImpl_setSurface(HWGContextImpl *c, void *s)
{
    if (HWGContextImpl_getRenderer(c) != 0) {
        c->width = HWGPlatformSurfaceImpl_getWidth(s);
        c->height = HWGPlatformSurfaceImpl_getHeight(s);
    }
}

void *HWGContextImpl_getRenderer(HWGContextImpl *c)
{
    if (c->renderer == 0) {
        c->renderer = c->funcs->create(c->ctx, c->gl);
        if (c->renderer == 0) {
            hgError(c->ctx, 6, "Draw backend init failed");
            return 0;
        }
    }
    return c->renderer;
}

void *HWGContextImpl_createFont(HWGContextImpl *c, HGJString *name, int size, int style)
{
    const jchar *end = 0;
    const jchar *s;
    void *f;

    hwgFontMode = style;
    if (!HWGContextImpl_checkIsCurrent(c))
        return 0;
    if (name == 0) {
        hgError(c->ctx, 1, "Null name");
        return 0;
    }
    s = hgjStringChars(name, &end);
    f = HWGFont_create(c, s, end - s, size, style);
    if (f == 0)
        fprintf(stderr, "[hwg] HWGFont_create returns NULL\n");
    hgjStringRelease(name);
    return f;
}

void *HWGContextImpl_createEmptyBitmap(HWGContextImpl *c, unsigned format, int w, int h)
{
    void *b;

    if (!HWGContextImpl_checkIsCurrent(c))
        return 0;
    b = HWGBitmap_create(c);
    if (b == 0)
        return 0;
    if (!HWGBitmap_initEmpty(b, format, w, h)) {
        hgObjectAbort(b);
        return 0;
    }
    return b;
}

void *HWGContextImpl_createBitmapFromFile(HWGContextImpl *c, unsigned format, HGJString *path, int keep)
{
    void *b;
    int ok;

    if (!HWGContextImpl_checkIsCurrent(c))
        return 0;
    if (path == 0) {
        hgError(c->ctx, 1, "Null string");
        return 0;
    }
    b = HWGBitmap_create(c);
    if (b == 0)
        return 0;
    ok = HWGBitmap_initFromFile(b, format, hgjStringUTFDefault(path), keep);
    hgjStringRelease(path);
    if (ok)
        return b;
    hgObjectAbort(b);
    return 0;
}

void *HWGContextImpl_createBitmapFromResource(HWGContextImpl *c, int high, int id, int keep)
{
    void *b;

    if (!HWGContextImpl_checkIsCurrent(c))
        return 0;
    b = HWGBitmap_create(c);
    if (b == 0)
        return 0;
    if (!HWGBitmap_initFromResource(b, high, id, keep)) {
        hgObjectAbort(b);
        return 0;
    }
    return b;
}

void *HWGContextImpl_createBitmapFromStream(HWGContextImpl *c, unsigned format, int keep)
{
    void *b;

    if (!HWGContextImpl_checkIsCurrent(c))
        return 0;
    b = HWGBitmap_create(c);
    if (b == 0)
        return 0;
    if (!HWGBitmap_initStream(b, format, keep)) {
        hgObjectAbort(b);
        return 0;
    }
    return b;
}

void *HWGContextImpl_createUninitializedBitmap(HWGContextImpl *c, int format, int keep)
{
    HWGDrawable *b = HWGBitmap_create(c);

    if (b == 0)
        return 0;
    ((int *)b)[31] = format;
    hwgSetFlag(b, 0x40, keep);
    return b;
}

void *HWGContextImpl_createComposite(HWGContextImpl *c, int w, int h)
{
    if (!HWGContextImpl_checkIsCurrent(c))
        return 0;
    return HWGComposite_create(c, w, h);
}

void *HWGContextImpl_createTextElementString(HWGContextImpl *c, void *font, HGJString *s, int color)
{
    void *ctx = c->ctx;
    void *t;

    if (!HWGContextImpl_checkIsCurrent(c))
        return 0;
    t = HWGTextElement_create(c);
    if (t == 0)
        return 0;
    HWGTextElement_setStringFromString(t, s);
    HWGTextElement_setColor(t, color);
    HWGTextElement_setFont(t, font);
    if (hgHasError(ctx)) {
        hgObjectAbort(t);
        return 0;
    }
    return t;
}

void *HWGContextImpl_createTextElementArray(HWGContextImpl *c, void *font, HGJArray *a, int off, int n, int color)
{
    void *ctx = c->ctx;
    void *t;

    if (!HWGContextImpl_checkIsCurrent(c))
        return 0;
    t = HWGTextElement_create(c);
    if (t == 0)
        return 0;
    HWGTextElement_setStringFromArray(t, a, off, n);
    HWGTextElement_setColor(t, color);
    HWGTextElement_setFont(t, font);
    if (hgHasError(ctx)) {
        hgObjectAbort(t);
        return 0;
    }
    return t;
}

void HWGContextImpl_clear(HWGContextImpl *c, unsigned color)
{
    if (HWGContextImpl_checkIsCurrent(c))
        c->clearColor = color;
}

void HWGContextImpl_draw(HWGContextImpl *c, HWGDrawable *d)
{
    void *r;
    int w, h;
    HWGRenderState s;

    if (!HWGContextImpl_checkIsCurrent(c))
        return;
    if (hwgHasFlag(d->flags, 1) && d != c->last) {
        HWGComposite_invalidate(d);
        c->last = d;
    }
    r = HWGContextImpl_getRenderer(c);
    c->funcs->setViewport(r, c->width, c->height);
    HWGDrawable_validate(d);
    c->funcs->clear(r, c->clearColor);
    w = c->width;
    h = c->height;
    s.x = 0;
    s.y = 0;
    s.w = w;
    s.h = h;
    s.tx = 0.0f;
    s.ty = 0.0f;
    s.opacity = 1.0f;
    s.mask = 0;
    HWGDrawable_render(d, &s);
    HWGDrawable_commit(d);
    if (c->funcs->hasError(r))
        hgError(c->ctx, 6, "Drawbackend error");
}

void HWGContextImpl_readPixels(HWGContextImpl *c, HGJArray *a)
{
    void *ctx = c->ctx;
    int len = hgjArrayLength(a);
    int n = c->width * c->height;
    void *p;

    if (!HWGContextImpl_checkIsCurrent(c))
        return;
    if (a == 0) {
        hgError(ctx, 1, "null pixel array");
        return;
    }
    if (len < n) {
        hgError(ctx, 5, "pixel array too small");
        return;
    }
    p = hgjArrayIntsRW2(a, 0, n);
    c->funcs->readPixels(HWGContextImpl_getRenderer(c), p, c->width, c->height);
    hgjArrayRelease(a);
}

int HWGContextImpl_allocatedVidMem(HWGContextImpl *c)
{
    void *r;

    if (!HWGContextImpl_checkIsCurrent(c))
        return 0;
    r = HWGContextImpl_getRenderer(c);
    return c->funcs->getTextureMemory(r);
}
