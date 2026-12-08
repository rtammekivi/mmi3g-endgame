#include <stdio.h>
#include <string.h>
#include "hwg.h"

typedef struct HWGTextElement {
    HWGDrawable base;
    jchar *chars;
    int length;
    int unk7c;
    int unk80;
    HWGFont *font;
} HWGTextElement;

extern int hgFontKerning(void *face, short a, short b, float *k, int flags) __asm__("FUN_00007124");
extern int hgFloor(int x) __asm__("FUN_0004306c");
extern int hgFloatToInt(int x) __asm__("FUN_00042440");
extern int hgObjectReplace(void *owner, void *old, void *obj);
extern int hgjArrayLength(HGJArray *a);
extern jshort *hgjArrayShorts(HGJArray *a, int i, int n);
extern void hgjArrayRelease(HGJArray *a);
extern const jchar *hgjStringChars(HGJString *s, const jchar **end);
extern void hgjStringRelease(HGJString *s);

static __inline__ int hwgCeil(float x)
{
    HGFloat u;

    u.f = x;
    return hgFloatToInt(hgFloor(u.i ^ 0x80000000) ^ 0x80000000);
}

static __inline__ void hwgTextAcquire(HWGFont *f, const jchar *s, int n)
{
    int i;

    for (i = 0; i < n; i++)
        hwgGlyphCacheAdd(f->cache, s[i]);
}

static __inline__ void hwgTextRelease(HWGFont *f, const jchar *s, int n)
{
    int i;

    for (i = 0; i < n; i++)
        hwgGlyphCacheRelease(f->cache, s[i]);
}

void HWGTextElement_destroy(HWGTextElement *t);

void HWGTextElement_updateDimensions(HWGTextElement *t)
{
    float w = 0;
    HWGGlyphEntry *g = 0;
    float k;
    int i;

    hgFontSetSize(t->font->face, t->font->size);
    for (i = 0; i < t->length; i++) {
        g = 0;
        hwgGlyphCacheGet(t->font->cache, t->chars[i], &g);
        if (g == 0) {
            fprintf(stderr, "[hwg]: Warning - glyph not found in cache (updateDimensions)\n");
            fprintf(stderr, "[hwg]: content was %d\n", t->chars[i]);
            break;
        }
        w += g->glyph.advance;
        if (i > 0 && hgFontKerning(t->font->face, t->chars[i - 1], t->chars[i], &k, 0))
            w += k;
    }
    t->base.width = hwgCeil(w);
    t->base.height = t->font->maxAscent - t->font->maxDescent;
}

HWGTextElement *HWGTextElement_create(HWGContextImpl *c)
{
    void *ctx = c->ctx;
    HWGTextElement *t = hgAllocChecked(ctx, sizeof(HWGTextElement), 0, 0, 0);

    if (t == 0)
        return 0;
    if (!hgObjectCreate(t, 3, 7, (void (*)(void *))HWGTextElement_destroy, ctx)) {
        hgFree(ctx, t);
        return 0;
    }
    HWGDrawable_init(&t->base, c);
    hwgSetFlag(&t->base, 4, 1);
    hwgSetFlag(&t->base, 8, 1);
    t->chars = 0;
    t->length = 0;
    t->unk7c = 0;
    t->unk80 = 0;
    t->font = 0;
    t->base.height = -1;
    t->base.width = -1;
    return t;
}

void HWGTextElement_destroy(HWGTextElement *t)
{
    void *ctx = t->base.ctx;

    HWGDrawable_done(&t->base);
    if (t->font != 0) {
        hwgTextRelease(t->font, t->chars, t->length);
        t->font->refs--;
    }
    if (t->chars != 0)
        hgFree(ctx, t->chars);
    hgObjectDone(t);
    hgFree(ctx, t);
}

void HWGTextElement_setStringFromString(HWGTextElement *t, HGJString *str)
{
    void *ctx = t->base.ctx;
    const jchar *end;
    const jchar *s;
    int n;

    {
        register const jchar *z __asm__("r0") = 0;

        end = z;
    }

    if (!HWGContextImpl_checkIsCurrent(t->base.context))
        return;
    if (str == 0) {
        hgError(ctx, 1, "Null string");
        return;
    }
    s = hgjStringChars(str, &end);
    n = end - s;
    if (n > 0x1000) {
        hgjStringRelease(str);
        hgError(ctx, 2, "string size exceeds the maximum allowed");
        return;
    }
    if (t->length < n) {
        jchar *p = hgRealloc(ctx, t->chars, n * 2);

        if (p == 0) {
            hgjStringRelease(str);
            hgError(ctx, 3, 0);
            return;
        }
        t->chars = p;
    }
    if (t->font != 0) {
        hwgTextAcquire(t->font, s, n);
        hwgTextRelease(t->font, t->chars, t->length);
    }
    memcpy(t->chars, s, n * 2);
    hgjStringRelease(str);
    t->length = n;
    t->base.flags |= 8;
    t->base.width = -1;
}

void HWGTextElement_setStringFromArray(HWGTextElement *t, HGJArray *a, int off, int n)
{
    void *ctx = t->base.ctx;
    jshort *s;
    int len;

    if (!HWGContextImpl_checkIsCurrent(t->base.context))
        return;
    if (a == 0) {
        hgError(ctx, 1, 0);
        return;
    }
    len = hgjArrayLength(a);
    if (off < 0 || n < 0 || off + n > len) {
        hgError(ctx, 5, 0);
        return;
    }
    if (n > 0x1000) {
        hgError(ctx, 2, "string size exceeds the maximum allowed");
        return;
    }
    s = hgjArrayShorts(a, off, n);
    if (t->length < n) {
        jchar *p = hgRealloc(ctx, t->chars, n * 2);

        if (p == 0) {
            hgjArrayRelease(a);
            hgError(ctx, 3, 0);
            return;
        }
        t->chars = p;
    }
    if (t->font != 0) {
        hwgTextAcquire(t->font, (jchar *)s, n);
        hwgTextRelease(t->font, t->chars, t->length);
    }
    memcpy(t->chars, s, n * 2);
    hgjArrayRelease(a);
    t->length = n;
    t->base.flags |= 8;
    t->base.width = -1;
}

void HWGTextElement_setColor(HWGTextElement *t, int color)
{
    t->base.color = color;
    hwgDrawableInvalidate(&t->base);
}

int HWGTextElement_getColor(HWGTextElement *t)
{
    return t->base.color;
}

void HWGTextElement_setFont(HWGTextElement *t, HWGFont *f)
{
    void *ctx = t->base.ctx;

    if (!HWGContextImpl_checkIsCurrent(t->base.context))
        return;
    if (f == 0) {
        hgError(ctx, 1, 0);
        return;
    }
    if (t->base.context != f->context) {
        hgError(ctx, 2, "Objects belong to different contexts");
        return;
    }
    if (!hgObjectReplace(t, t->font, f)) {
        hgOutOfMemory(ctx);
        return;
    }
    hwgTextAcquire(f, t->chars, t->length);
    if (t->font != 0) {
        hwgTextRelease(t->font, t->chars, t->length);
        t->font->refs--;
    }
    t->font = f;
    f->refs++;
    t->base.flags |= 8;
    t->base.width = -1;
    t->base.height = -1;
}

HWGFont *HWGTextElement_getFont(HWGTextElement *t)
{
    return t->font;
}

void HWGTextElement_setBaselinePos(HWGTextElement *t, int x, int y)
{
    t->unk7c = x;
    t->unk80 = y;
    hwgDrawableInvalidate(&t->base);
}

int HWGTextElement_getWidth(HWGTextElement *t)
{
    if (!HWGContextImpl_checkIsCurrent(t->base.context))
        return 0;
    if (t->base.width == -1)
        HWGTextElement_updateDimensions(t);
    return t->base.width;
}

int HWGTextElement_updateDrawList(HWGTextElement *t)
{
    HWGGlyphEntry *g = 0;
    int i;

    for (i = 0; i < t->length; i++) {
        hwgGlyphCacheGet(t->font->cache, t->chars[i], &g);
        if (g == 0) {
            fprintf(stderr, "[hwg]: Warning - glyph not found in cache (updateDrawList) - content: %d\n",
                    t->chars[i]);
            return 0;
        }
    }
    return 1;
}

int HWGTextElement_validate(HWGTextElement *t)
{
    if (t->base.width == -1 || t->base.height == -1)
        HWGTextElement_updateDimensions(t);
    if (hwgHasFlag(t->base.flags, 8) && HWGTextElement_updateDrawList(t)) {
        hwgSetFlag(&t->base, 8, 0);
        return 1;
    }
    return 0;
}
