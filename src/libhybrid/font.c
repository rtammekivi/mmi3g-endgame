#include <string.h>
#include "hwg.h"

typedef struct HWGGlyph {
    int unk00[9];
    float advance;
} HWGGlyph;

typedef struct HWGFontPages {
    int n;
    void **slots;
} HWGFontPages;

typedef struct HWGFont {
    void *ctx;
    int unk04;
    int refs;
    HWGContextImpl *context;
    void *face;
    int size;
    int ascent;
    int descent;
    int height;
    int leading;
    int maxAscent;
    int maxDescent;
    int maxAdvance;
    void *cache;
    int maxW;
    int maxH;
    HWGFontPages pages;
} HWGFont;

extern void *HWGContextImpl_getPlatformImpl(HWGContextImpl *c);
extern void *hgPoolAlloc(void *pool, int format, int w, int h) __asm__("FUN_0001c030");
extern void hgPoolFree(void *pool, void *e) __asm__("FUN_0001c13c");
extern void *hgFontOpen(void *impl, const jchar *name, int n, int style) __asm__("FUN_00006ec4");
extern const jchar *hgFontFamilyName(void *face, int *len) __asm__("FUN_00006f30");
extern int hgFontStyle(void *face) __asm__("FUN_00006f42");
extern void hgFontSetSize(void *face, int size) __asm__("FUN_00006f50");
extern void hgFontGetMetrics(void *face, int *m) __asm__("FUN_00006fc0");
extern void hgFontGetMaxGlyph(void *face, int *w, int *h) __asm__("FUN_0000709c");
extern int hgFontKerning(void *face, short a, short b, float *k, int flags) __asm__("FUN_00007124");
extern void *hwgGlyphCacheCreate(HWGFont *f, int w, int h) __asm__("FUN_00018f78");
extern void hwgGlyphCacheDestroy(void *c) __asm__("FUN_000190ac");
extern void hwgGlyphCacheAdd(void *c, short ch) __asm__("FUN_00019504");
extern void hwgGlyphCacheRelease(void *c, short ch) __asm__("FUN_00019588");
extern void hwgGlyphCacheGet(void *c, short ch, HWGGlyph **g) __asm__("FUN_00019600");
extern int hgFloor(int x) __asm__("FUN_0004306c");
extern int hgFloatToInt(int x) __asm__("FUN_00042440");
extern int hgjArrayLength(HGJArray *a);
extern jshort *hgjArrayShorts(HGJArray *a, int i, int n);
extern jshort *hgjArrayShortsRW(HGJArray *a, int i, int n);
extern void hgjArrayRelease(HGJArray *a);
extern const jchar *hgjStringChars(HGJString *s, const jchar **end);
extern void hgjStringRelease(HGJString *s);

static __inline__ int hwgCeil(float x)
{
    HGFloat u;

    u.f = x;
    return hgFloatToInt(hgFloor(u.i ^ 0x80000000) ^ 0x80000000);
}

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
    f->size = size0;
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

void HWGFont_destroy(HWGFont *f)
{
    void *ctx = f->ctx;
    int i;

    f->context->refs--;
    if (f->cache != 0)
        hwgGlyphCacheDestroy(f->cache);
    if (f->pages.slots != 0) {
        for (i = 0; i < f->pages.n; i++)
            if (f->pages.slots[i] != 0)
                hgPoolFree(f->context->pool, f->pages.slots[i]);
        hgFree(ctx, f->pages.slots);
    }
    hgObjectDone(f);
    hgFree(ctx, f);
}

void *HWGFont_getPage(HWGFont *f, unsigned i)
{
    while (f->pages.n < i + 1) {
        void *ctx = f->ctx;
        void **s = hgRealloc(ctx, f->pages.slots, f->pages.n * 4 + 8);

        if (s == 0)
            return 0;
        *(long long *)(s + f->pages.n) = 0;
        f->pages.slots = s;
        f->pages.n += 2;
    }
    if (f->pages.slots[i] == 0)
        f->pages.slots[i] = hgPoolAlloc(f->context->pool, 3, f->maxW, f->maxH);
    return f->pages.slots[i];
}

int HWGFont_getSize(HWGFont *f)
{
    return f->size;
}

int HWGFont_getFamilyName(HWGFont *f, HGJArray *a)
{
    void *ctx = f->ctx;
    int len;
    const jchar *s = hgFontFamilyName(f->face, &len);
    int n;
    int l;
    jshort *d;

    if (a == 0)
        return 0;
    n = len;
    l = hgjArrayLength(a);
    if (l < n)
        n = l;
    d = hgjArrayShortsRW(a, 0, n);
    if (d == 0) {
        hgError(ctx, 3, 0);
        return 0;
    }
    memcpy(d, s, n * 2);
    hgjArrayRelease(a);
    return n;
}

int HWGFont_getStyle(HWGFont *f)
{
    return hgFontStyle(f->face);
}

int HWGFont_charWidth(HWGFont *f, jchar ch)
{
    HWGGlyph *g;

    if (!HWGContextImpl_checkIsCurrent(f->context))
        return 0;
    hwgGlyphCacheAdd(f->cache, ch);
    hwgGlyphCacheGet(f->cache, ch, &g);
    hwgGlyphCacheRelease(f->cache, ch);
    return hwgCeil(g->advance);
}

int HWGFont_charsWidth(HWGFont *f, HGJArray *a, int off, int n)
{
    void *ctx = f->ctx;
    float w = 0;
    HWGGlyph *g;
    float k;
    jshort *s;
    int i;

    if (!HWGContextImpl_checkIsCurrent(f->context))
        return 0;
    if (a == 0) {
        hgError(ctx, 1, 0);
        return 0;
    }
    if (off < 0 || off + n > hgjArrayLength(a)) {
        hgError(ctx, 5, 0);
        return 0;
    }
    s = hgjArrayShorts(a, off, n);
    if (s == 0) {
        hgError(ctx, 3, 0);
        return 0;
    }
    hgFontSetSize(f->face, f->size);
    for (i = 0; i < n; i++) {
        hwgGlyphCacheAdd(f->cache, s[i]);
        hwgGlyphCacheGet(f->cache, s[i], &g);
        hwgGlyphCacheRelease(f->cache, s[i]);
        w += g->advance;
        if (i > 0 && hgFontKerning(f->face, s[i - 1], s[i], &k, 0))
            w += k;
    }
    hgjArrayRelease(a);
    return hwgCeil(w);
}

int HWGFont_stringWidth(HWGFont *f, HGJString *str)
{
    void *ctx = f->ctx;
    float w = 0;
    const jchar *s = 0;
    const jchar *end = 0;
    const jchar *prev = 0;
    HWGGlyph *g;
    float k;

    if (!HWGContextImpl_checkIsCurrent(f->context))
        return 0;
    if (str == 0) {
        hgError(ctx, 1, "null string");
        return 0;
    }
    s = hgjStringChars(str, &end);
    hgFontSetSize(f->face, f->size);
    for (; s < end; prev = s, s++) {
        hwgGlyphCacheAdd(f->cache, *s);
        hwgGlyphCacheGet(f->cache, *s, &g);
        hwgGlyphCacheRelease(f->cache, *s);
        w += g->advance;
        if (prev != 0 && hgFontKerning(f->face, *prev, *s, &k, 0))
            w += k;
    }
    hgjStringRelease(str);
    return hwgCeil(w);
}

int HWGFont_getAscent(HWGFont *f)
{
    return f->ascent;
}

int HWGFont_getDescent(HWGFont *f)
{
    return f->descent;
}

int HWGFont_getHeight(HWGFont *f)
{
    return f->height;
}

int HWGFont_getLeading(HWGFont *f)
{
    return f->leading;
}

int HWGFont_getMaxAscent(HWGFont *f)
{
    return f->maxAscent;
}

int HWGFont_getMaxDescent(HWGFont *f)
{
    return f->maxDescent;
}

int HWGFont_getMaxAdvance(HWGFont *f)
{
    return f->maxAdvance;
}
