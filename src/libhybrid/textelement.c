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

extern int hgFontKerning(void *face, short a, short b, float *kx, float *ky) __asm__("FUN_00007124");
extern int hgFrac(int x) __asm__("FUN_00042f20") __attribute__((const));
extern int hgFloor(int x) __asm__("FUN_0004306c") __attribute__((const));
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

static __inline__ float hwgFrac(float x)
{
    HGFloat u;
    float f;

    u.f = x;
    u.i = hgFrac(u.i);
    f = u.f;
    return f;
}

static __inline__ float hwgFloor(float x)
{
    HGFloat u;
    float f;

    u.f = x;
    u.i = hgFloor(u.i);
    f = u.f;
    return f;
}

static __inline__ int hwgNonZero(float x)
{
    return x != 0;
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
void HWGDrawable_releaseEffects(HWGDrawable *d);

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
    void *ctx = t->base.ctx;
    HWGContextImpl *c = t->base.context;
    void *r = HWGContextImpl_getRenderer(c);
    HWGGlyphEntry *g;
    HGLQuad *buf, *q;
    float x, y, kx, ky;
    int ox, oy, i, n, len;

    if (t->base.mesh != 0) {
        c->funcs->meshDestroy(r, t->base.mesh);
        t->base.mesh = 0;
    }
    {
        register HWGGlyphEntry *z __asm__("r0") = 0;

        len = t->length;
        g = z;
    }
    x = 0;
    y = 0;
    i = 0;
    n = 0;
    buf = hgTempAlloc(ctx, len * sizeof(HGLQuad));
    if (buf == 0) {
        hgOutOfMemory(ctx);
        return 0;
    }
    q = buf;
    hgFontSetSize(t->font->face, t->font->size);
    while (i < t->length) {
        g = 0;
        hwgGlyphCacheGet(t->font->cache, t->chars[i], &g);
        if (g == 0) {
            fprintf(stderr, "[hwg]: Warning - glyph not found in cache (updateDrawList) - content: %d\n",
                    t->chars[i]);
            break;
        }
        if (hgHasError(ctx)) {
            hgTempFree(ctx, buf);
            return 0;
        }
        if (g != 0 && g->glyph.w != 0) {
            HGFloat ux, uf;
            float fx, px, fy, py;

            ux.f = x;
            uf.i = hgFrac(ux.i);
            fx = uf.f;
            fy = hwgFrac(y);
            hgPoolOffset(t->font->pages.slots[g->page], &ox, &oy);
            if (!hwgNonZero(fx))
                px = x;
            else {
                float f;

                uf.i = hgFloor(ux.i);
                f = uf.f;
                px = f + hwgFloor(fx + 0.5f);
            }
            if (!hwgNonZero(fy))
                py = y;
            else
                py = hwgFloor(y) + hwgFloor(fy + 0.5f);
            q->x = g->glyph.left + px;
            q->y = py - g->glyph.top;
            q->w = g->glyph.w;
            q->h = g->glyph.h;
            q->texture = hgPoolTexture(t->font->pages.slots[g->page]);
            q->sx = g->x + ox;
            q->sy = g->y + oy;
            q->sw = g->glyph.w;
            q->sh = g->glyph.h;
            n++;
            q++;
        }
        i++;
        if (i < t->length) {
            x += g->glyph.advance;
            y += g->glyph.advanceY;
            if (hgFontKerning(t->font->face, t->chars[i - 1], t->chars[i], &kx, &ky)) {
                x += kx;
                y += ky;
            }
        }
    }
    if (n > 0) {
        t->base.mesh = c->funcs->meshCreate(r, buf, n);
        if (t->base.mesh == 0) {
            hgTempFree(ctx, buf);
            hgOutOfMemory(ctx);
            return 0;
        }
    }
    hgTempFree(ctx, buf);
    HWGDrawable_releaseEffects(&t->base);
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
