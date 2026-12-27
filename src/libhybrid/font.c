#include <string.h>
#include "hwg.h"

extern int hgFloor(int x);
extern int hgFloatToInt(int x);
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
    const jchar *s = hwgFontFamilyName(f, &len);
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
    return hwgFontStyleOf(f);
}

int HWGFont_charWidth(HWGFont *f, jchar ch)
{
    HWGGlyphEntry *g;

    if (!HWGContextImpl_checkIsCurrent(f->context))
        return 0;
    hwgGlyphCacheAdd(f->cache, ch);
    hwgGlyphCacheGet(f->cache, ch, &g);
    hwgGlyphCacheRelease(f->cache, ch);
    return hwgCeil(g->glyph.advance);
}

int HWGFont_charsWidth(HWGFont *f, HGJArray *a, int off, int n)
{
    void *ctx = f->ctx;
    float w = 0;
    HWGGlyphEntry *g;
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
    hwgFontSetSize(f);
    for (i = 0; i < n; i++) {
        hwgGlyphCacheAdd(f->cache, s[i]);
        hwgGlyphCacheGet(f->cache, s[i], &g);
        hwgGlyphCacheRelease(f->cache, s[i]);
        w += g->glyph.advance;
        if (i > 0 && hwgFontKerning(f, s[i - 1], s[i], &k, 0))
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
    HWGGlyphEntry *g;
    float k;

    if (!HWGContextImpl_checkIsCurrent(f->context))
        return 0;
    if (str == 0) {
        hgError(ctx, 1, "null string");
        return 0;
    }
    s = hgjStringChars(str, &end);
    hwgFontSetSize(f);
    for (; s < end; prev = s, s++) {
        hwgGlyphCacheAdd(f->cache, *s);
        hwgGlyphCacheGet(f->cache, *s, &g);
        hwgGlyphCacheRelease(f->cache, *s);
        w += g->glyph.advance;
        if (prev != 0 && hwgFontKerning(f, *prev, *s, &k, 0))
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
