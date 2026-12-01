#include <stdio.h>
#include <string.h>
#include "hwg.h"

extern int hgFontRender(void *face, short ch, void **bitmap, HWGGlyph *g) __asm__("FUN_00007278");
extern void hgFontFreeBitmap(void *face) __asm__("FUN_00007538");

static void *hwgGlyphAlloc(void *ctx, int size)
{
    return hgAlloc(ctx, size, 0, 0, 0);
}

static void hwgGlyphFree(void *ctx, void *p)
{
    hgFree(ctx, p);
}

HWGGlyphCache *hwgGlyphCacheCreate(HWGFont *f, int w, int h)
{
    HWGGlyphCache *c = hgAlloc(f->ctx, sizeof(HWGGlyphCache), 0, 0, 0);
    HWGHashAlloc a;

    if (c == 0)
        return 0;
    memset(c, 0, sizeof(HWGGlyphCache));
    c->lru = 0;
    c->font = f;
    c->ctx = f->ctx;
    c->w = w;
    c->h = h;
    c->cols = f->maxW / w;
    c->rows = f->maxH / h;
    c->perPage = c->cols * c->rows;
    c->used = 0;
    c->hash = hgAlloc(c->ctx, sizeof(HWGHash), 0, 0, 0);
    if (c->hash == 0) {
        hgFree(c->ctx, c);
        return 0;
    }
    a.ctx = c->ctx;
    a.alloc = (void *(*)(void *, int, const char *))hwgGlyphAlloc;
    a.free = hwgGlyphFree;
    if (hwgHashInit(c->hash, hwgHashInt, hwgHashIntEquals, &a) == 0)
        return c;
    hgFree(c->ctx, c->hash);
    c->hash = 0;
    hgFree(c->ctx, c);
    return 0;
}

void hwgGlyphCacheDestroy(HWGGlyphCache *c)
{
    HWGGlyphEntry *e = c->lru;
    int i;

    while (e != 0) {
        HWGGlyphEntry *next = e->next;

        if (hwgHashGet(c->hash, e->ch) == 0)
            hgFree(c->ctx, e);
        e = next;
    }
    if (c->hash != 0) {
        i = hwgHashNext(c->hash, -1);
        while (i != -1) {
            e = c->hash->values[i];
            hgFree(c->ctx, e);
            i = hwgHashNext(c->hash, i);
        }
        hwgHashDone(c->hash);
        hgFree(c->ctx, c->hash);
        c->hash = 0;
    }
    hgFree(c->ctx, c);
}

void hwgGlyphCacheSlot(HWGGlyphCache *c, unsigned i, int *page, int *x, int *y)
{
    *page = i / c->perPage;
    i %= c->perPage;
    *x = i % c->cols * c->w;
    *y = i / c->cols * c->h;
}

void hwgGlyphCachePush(HWGGlyphCache *c, HWGGlyphEntry *e)
{
    e->next = c->lru;
    if (c->lru != 0)
        c->lru->prev = e;
    c->lru = e;
}

void hwgGlyphCacheUnlink(HWGGlyphCache *c, HWGGlyphEntry *e)
{
    if (e->prev != 0)
        e->prev->next = e->next;
    if (e->next != 0)
        e->next->prev = e->prev;
    if (c->lru == e)
        c->lru = e->next;
    e->prev = 0;
    e->next = 0;
}

static __inline__ int hwgGlyphCacheFull(HWGGlyphCache *c)
{
    int full = 0;

    if (c->used != 0 && c->used % c->perPage == 0)
        full = 1;
    return full;
}

HWGGlyphEntry *hwgGlyphCacheNewEntry(HWGGlyphCache *c)
{
    HWGGlyphEntry *e;
    unsigned i;

    if (c->lru != 0 && hwgGlyphCacheFull(c)) {
        e = c->lru;
        hwgGlyphCacheUnlink(c, e);
        hwgHashRemove(c->hash, e->ch, 0, 0);
        return e;
    }
    i = c->used;
    e = hgAlloc(c->ctx, sizeof(HWGGlyphEntry), 0, 0, 0);
    if (e == 0)
        return 0;
    e->index = i;
    e->refs = 0;
    e->next = 0;
    e->prev = 0;
    c->used++;
    return e;
}

void hwgGlyphCacheRecycle(HWGGlyphCache *c, HWGGlyphEntry *e)
{
    hwgGlyphCachePush(c, e);
}

HWGGlyphEntry *hwgGlyphCacheLoad(HWGGlyphCache *c, short ch)
{
    void *r = 0;
    int page = 0;
    int x = 0;
    int y = 0;
    void *bitmap = 0;
    HWGFont *f = c->font;
    HWGGlyphEntry *e;
    void *tex;

    r = HWGContextImpl_getRenderer(f->context);
    if (r == 0)
        return 0;
    e = hwgGlyphCacheNewEntry(c);
    if (e == 0) {
        hgError(c->ctx, 3, "Couldn't allocate glyph entry");
        return 0;
    }
    hwgGlyphCacheSlot(c, e->index, &page, &x, &y);
    tex = HWGFont_getPage(f, page);
    if (tex == 0) {
        hgError(c->ctx, 3, "Couldn't allocate glyph table");
        hwgGlyphCacheRecycle(c, e);
        return 0;
    }
    if (!hgFontRender(c->font->face, ch, &bitmap, &e->glyph)) {
        hwgGlyphCacheRecycle(c, e);
        return 0;
    }
    if (bitmap != 0) {
        int tx = 0;
        int ty = 0;

        hgPoolOffset(tex, &tx, &ty);
        c->font->context->funcs->textureUpload(r, hgPoolTexture(tex), tx + x, ty + y, e->glyph.w, e->glyph.h, bitmap);
    }
    hgFontFreeBitmap(c->font->face);
    e->ch = ch;
    e->page = page;
    e->x = x;
    e->y = y;
    if (hwgHashPut(c->hash, ch, e) == 0)
        return e;
    hgError(c->ctx, 3, "Couldn't grow glyph hash");
    hwgGlyphCacheRecycle(c, e);
    return 0;
}

void hwgGlyphCacheAdd(HWGGlyphCache *c, short ch)
{
    HWGGlyphEntry *e = hwgHashGet(c->hash, ch);

    if (e == 0) {
        hgFontSetSize(c->font->face, c->font->size);
        e = hwgGlyphCacheLoad(c, ch);
        if (e == 0)
            return;
    } else if (e->refs == 0) {
        hwgGlyphCacheUnlink(c, e);
    }
    e->refs++;
}

void hwgGlyphCacheRelease(HWGGlyphCache *c, short ch)
{
    HWGGlyphEntry *e;

    if (c == 0)
        fprintf(stderr, "[hwg] HWGGlyphCache does not exist (decReference)\n");
    e = hwgHashGet(c->hash, ch);
    if (e != 0 && --e->refs == 0)
        hwgGlyphCacheRecycle(c, e);
}

void hwgGlyphCacheGet(HWGGlyphCache *c, short ch, HWGGlyphEntry **out)
{
    HWGGlyphEntry *e;

    if (c == 0)
        fprintf(stderr, "[hwg] HWGGlyphCache does not exist (decReference)\n");
    e = hwgHashGet(c->hash, ch);
    if (e == 0) {
        fprintf(stderr, "[hwg]: Warning - glyph not found in cache (getGlyphData)\n");
        fprintf(stderr, "[hwg]: charCode was %d\n", ch);
    }
    *out = e;
}
