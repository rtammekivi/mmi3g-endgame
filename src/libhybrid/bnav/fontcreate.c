#include <string.h>
#include "hwg.h"

static __inline__ int hwgMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

void HWGFont_destroy(HWGFont *f);

void hwgFontPageSize(HWGContextImpl *c, int *w, int *h)
{
    void *r = HWGContextImpl_getRenderer(c);
    int maxW;
    int maxH;

    c->funcs->getMaxTextureSize(r, &maxW, &maxH);
    if (w != 0)
        *w = hwgMin(maxW, 512);
    if (h != 0)
        *h = hwgMin(maxH, 512);
}

HWGFont *HWGFont_create(HWGContextImpl *c, const jchar *name, int n, int style, int size0)
{
    int size = size0;
    void *ctx = c->ctx;
    HWGFont *f = hgAllocChecked(ctx, sizeof(HWGFont), 0, 0, 0);
    int w;
    int h;

    if (f == 0)
        return 0;
    if (!hgObjectCreate(f, 3, 8, (void (*)(void *))HWGFont_destroy, ctx)) {
        hgFree(ctx, f);
        return 0;
    }
    f->refs = 0;
    c->refs++;
    f->context = c;
    f->face = 0;
    f->size = size;
    f->cache = 0;
    f->pages.slots = 0;
    f->funcs = hgFontGetFunctions();
    if (name == 0) {
        hgError(ctx, 1, "null name");
        return 0;
    }
    if (((style != 0) & (style != 2)) && ((style != 1) & (style != 3))) {
        hgObjectAbort(f);
        hgError(ctx, 2, "illegal style");
        return 0;
    }
    if (size < 1 || size > 256) {
        hgObjectAbort(f);
        hgError(ctx, 2, "illegal font size parameter");
        return 0;
    }
    f->face = 0;
    if (HWGContextImpl_getPlatformFonts(c) != 0) {
        f->funcs = hgBitmapFontGetFunctions();
        f->face = f->funcs->open(HWGContextImpl_getPlatformFonts(c), name, n, style, size);
    }
    if (f->face == 0) {
        if (HWGContextImpl_getPlatformImpl(c) != 0) {
            f->funcs = hgFontGetFunctions();
            f->face = f->funcs->open(HWGContextImpl_getPlatformImpl(c), name, n, style, size);
        }
        if (f->face == 0) {
            hgObjectAbort(f);
            hgError(ctx, 2, "unknown font file");
            return 0;
        }
    }
    f->pages.n = 4;
    hwgFontPageSize(c, &f->maxW, &f->maxH);
    f->pages.slots = hgAllocChecked(ctx, f->pages.n * 4, 0, 0, 0);
    if (f->pages.slots == 0) {
        hgObjectAbort(f);
        return 0;
    }
    memset(f->pages.slots, 0, f->pages.n * 4);
    f->funcs->setSize(f->face, size);
    f->funcs->getMetrics(f->face, &f->ascent);
    f->funcs->getMaxGlyph(f->face, &w, &h);
    if (w > f->maxW || h > f->maxH) {
        hgObjectAbort(f);
        hgError(ctx, 2, "illegal slot size");
        return 0;
    }
    f->cache = hwgGlyphCacheCreate(f, w, h);
    if (f->cache == 0) {
        hgObjectAbort(f);
        hgOutOfMemory(ctx);
        return 0;
    }
    return f;
}
