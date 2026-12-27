#include <string.h>
#include "hwg.h"

static __inline__ int hwgMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

void HWGFont_destroy(HWGFont *f);

HWGFont *HWGFont_create(HWGContextImpl *c, const jchar *name, int n, int style, int size0)
{
    int size = size0;
    void *ctx = c->ctx;
    void *r = HWGContextImpl_getRenderer(c);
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
        hgError(ctx, 2, "illegal size");
        return 0;
    }
    f->face = hgFontOpen(HWGContextImpl_getPlatformImpl(c), name, n, style);
    if (f->face == 0) {
        hgObjectAbort(f);
        hgError(ctx, 2, "unknown font file");
        return 0;
    }
    f->pages.n = 4;
    c->funcs->getMaxTextureSize(r, &f->maxW, &f->maxH);
    f->maxW = hwgMin(f->maxW, 512);
    f->maxH = hwgMin(f->maxH, 512);
    {
        HWGFontPages *p = &f->pages;

        p->slots = hgAllocChecked(ctx, f->pages.n * 4, 0, 0, 0);
        if (p->slots == 0) {
            hgObjectAbort(f);
            return 0;
        }
    }
    __asm__ ("" : : "r" (name));
    memset(f->pages.slots, 0, f->pages.n * 4);
    hgFontSetSize(f->face, size);
    hgFontGetMetrics(f->face, &f->ascent);
    hgFontGetMaxGlyph(f->face, &w, &h);
    if (w > f->maxW || h > f->maxH) {
        hgObjectAbort(f);
        hgError(ctx, 2, "illegal size");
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
