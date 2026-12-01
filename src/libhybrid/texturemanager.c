#include <string.h>
#include "hwg.h"

typedef struct HWGTexturePool HWGTexturePool;

struct HWGTextureEntry {
    HWGTexturePool *pool;
    HWGTextureEntry *next;
    int index;
};

typedef struct HWGTexturePage {
    void *texture;
    HWGTextureEntry *entries;
} HWGTexturePage;

struct HWGTexturePool {
    int format;
    int w;
    int h;
    int cols;
    int rows;
    int perPage;
    int allocated;
    int maxAllocated;
    HWGTextureEntry *free;
    int pageW;
    int pageH;
    HWGTexturePage *pages;
    int numPages;
    int maxPages;
};

struct HWGTextureManager {
    HWGContextImpl *context;
    HWGTexturePool **pools;
    int count;
    int capacity;
    int outside;
    int maxOutside;
};

int hgPoolAddPage(HWGTextureManager *m, HWGTexturePool *p)
{
    void *ctx = m->context->ctx;
    void *r = HWGContextImpl_getRenderer(m->context);
    HWGTexturePage *pg;
    HWGTextureEntry *prev;
    HWGTextureEntry *e;
    int base;
    int i;

    if (p->maxPages == p->numPages) {
        void *n = hgRealloc(ctx, p->pages, p->maxPages * 8 + 32);
        if (n == 0)
            return 0;
        p->pages = n;
        p->maxPages += 4;
    }
    pg = &p->pages[p->numPages];
    pg->entries = hgAlloc(ctx, p->perPage * 12, 0, 0, 0);
    if (pg->entries == 0)
        return 0;
    pg->texture = m->context->funcs->textureCreate(r, p->pageW, p->pageH, p->format);
    if (pg->texture == 0) {
        hgFree(ctx, pg->entries);
        return 0;
    }
    base = p->numPages * p->perPage;
    prev = 0;
    for (i = 0; i < p->perPage; i++) {
        e = &pg->entries[i];
        e->pool = p;
        e->index = base + i;
        e->next = 0;
        if (prev != 0)
            prev->next = e;
        prev = e;
    }
    pg->entries[p->perPage - 1].next = p->free;
    p->free = pg->entries;
    p->numPages++;
    return 1;
}

void hgPoolDestroyPool(HWGTextureManager *m, HWGTexturePool *p)
{
    void *ctx = m->context->ctx;
    void *r = HWGContextImpl_getRenderer(m->context);
    HWGTexturePage *pg;
    int i;

    for (i = 0; i < p->numPages; i++) {
        pg = &p->pages[i];
        if (pg->texture != 0)
            m->context->funcs->textureDestroy(r, pg->texture);
        if (pg->entries != 0)
            hgFree(ctx, pg->entries);
    }
    if (p->pages != 0)
        hgFree(ctx, p->pages);
    hgFree(ctx, p);
}

HWGTexturePool *hgPoolCreatePool(HWGTextureManager *m, int format, int w, int h, int size, int maxPage)
{
    void *ctx = m->context->ctx;
    HWGTexturePool *p;
    int maxW;
    int maxH;
    int cols;
    int rows;
    void *r;
    int area;
    int n;

    p = hgAlloc(ctx, 56, 0, 0, 0);
    if (p == 0)
        return 0;
    p->format = format;
    p->w = w;
    p->h = h;
    p->free = 0;
    p->pages = 0;
    p->maxPages = 0;
    p->numPages = 0;
    p->allocated = 0;
    p->maxAllocated = 0;
    r = HWGContextImpl_getRenderer(m->context);
    m->context->funcs->getMaxTextureSize(r, &maxW, &maxH);
    cols = maxW / w;
    rows = maxH / h;
    area = cols * rows;
    if (area == 0) {
        hgFree(ctx, p);
        return 0;
    }
    if (area <= maxPage) {
        p->cols = cols;
        p->rows = rows;
    } else {
        int best = 0x7fffffff;
        int bestCols = 1;
        int c;

        for (c = 1; c <= cols; c++) {
            int k = maxPage / c + (maxPage != maxPage / c * c);
            if (k <= rows && c * k < best) {
                best = c * k;
                bestCols = c;
            }
        }
        p->cols = bestCols;
        p->rows = best / bestCols;
    }
    p->perPage = p->cols * p->rows;
    p->pageW = w * p->cols;
    p->pageH = h * p->rows;
    if (size > 0) {
        n = size / p->perPage + (size != size / p->perPage * p->perPage);
        while (n-- != 0)
            if (!hgPoolAddPage(m, p))
                break;
    }
    return p;
}

HWGTexturePool *hgPoolFind(HWGTextureManager *m, int format, int w, int h)
{
    HWGTexturePool **pp;
    HWGTexturePool *p;
    int i;

    if (m->count == 0)
        return 0;
    pp = m->pools;
    for (i = 0; i < m->count; pp++, i++) {
        p = *pp;
        if (p->format == format && p->w >= w && p->h >= h)
            return p;
    }
    return 0;
}

void hgPoolPrintStats(HWGTextureManager *m)
{
    HWGTexturePool *p;
    int capacity = 0;
    int allocated = 0;
    int n;
    int i;

    hgLog(1, "===== A2DG TEXTURE MANAGER STATS");
    for (i = 0; i < m->count; i++) {
        p = m->pools[i];
        hgLog(1, "== %d. pool [%d %d %d] pagewidth: %d, pageheight %d, total: %d allocated: %d, maxallocated %d",
              i + 1, p->format, p->w, p->h, p->pageW, p->pageH, p->perPage * p->numPages, p->allocated,
              p->maxAllocated);
        allocated += p->allocated * p->w * p->h * (p->format == 3 ? 1 : 4);
        capacity += p->pageW * p->pageH * p->numPages * (p->format == 3 ? 1 : 4);
    }
    hgLog(1, "====> TOTAL IN POOLS: allocated %d kB, capacity %d kB, wasted %d kB", allocated / 1024,
          capacity / 1024, (capacity - allocated) / 1024);
    hgLog(1, "== allocations outside of pools allocated: %d, maxallocated %d", m->outside, m->maxOutside);
}

HWGTextureManager *hgPoolCreate(HWGContextImpl *c)
{
    void *ctx = c->ctx;
    HWGTextureManager *m = hgAlloc(ctx, 24, 0, 0, 0);

    if (m == 0)
        return 0;
    m->context = c;
    m->pools = 0;
    m->count = 0;
    m->capacity = 0;
    m->outside = 0;
    m->maxOutside = 0;
    return m;
}

void hgPoolDestroy(HWGTextureManager *m)
{
    void *ctx = m->context->ctx;
    int i;

    for (i = 0; i < m->count; i++)
        hgPoolDestroyPool(m, m->pools[i]);
    if (m->pools != 0)
        hgFree(ctx, m->pools);
    hgFree(ctx, m);
}

void *hgPoolTexture(HWGTextureEntry *e)
{
    if (e->pool == 0)
        return (void *)e->index;
    return e->pool->pages[e->index / e->pool->perPage].texture;
}

void hgPoolOffset(HWGTextureEntry *e, int *x, int *y)
{
    int i;

    if (e->pool == 0) {
        *x = 0;
        *y = 0;
        return;
    }
    i = e->index % e->pool->perPage;
    *x = i % e->pool->cols * e->pool->w;
    *y = i / e->pool->cols * e->pool->h;
}

static __inline__ int hgPoolMax(int a, int b)
{
    if (b > a)
        a = b;
    return a;
}

void *hgPoolAlloc(HWGTextureManager *m, int format, int w, int h)
{
    HWGTexturePool *p = hgPoolFind(m, format, w, h);
    void *ctx = m->context->ctx;
    HWGTextureEntry *e;

    if (p != 0) {
        if (p->free == 0) {
            hgPoolAddPage(m, p);
            if (p->free == 0)
                return 0;
        }
        e = p->free;
        p->free = e->next;
        p->allocated++;
        p->maxAllocated = hgPoolMax(p->allocated, p->maxAllocated);
    } else {
        void *r = HWGContextImpl_getRenderer(m->context);

        e = hgAlloc(ctx, 12, 0, 0, 0);
        if (e != 0) {
            e->pool = 0;
            e->index = (int)m->context->funcs->textureCreate(r, w, h, format);
            e->next = 0;
            if (e->index == 0) {
                hgFree(ctx, e);
                return 0;
            }
            m->outside++;
            m->maxOutside = hgPoolMax(m->outside, m->maxOutside);
        }
    }
    return e;
}

void hgPoolFree(HWGTextureManager *m, HWGTextureEntry *e)
{
    void *ctx = m->context->ctx;
    HWGTexturePool *p = e->pool;

    if (p == 0) {
        m->context->funcs->textureDestroy(HWGContextImpl_getRenderer(m->context), (void *)e->index);
        hgFree(ctx, e);
        m->outside--;
    } else {
        e->next = p->free;
        p->free = e;
        p->allocated--;
    }
}

int hgPoolInit(HWGTextureManager *m, int format, int w, int h, int size, int maxPage)
{
    int area = w * h;
    HWGTexturePool *p = hgPoolCreatePool(m, format, w, h, size, maxPage);
    void *n;
    int i;

    if (p == 0)
        return 0;
    if (m->count == m->capacity) {
        n = hgRealloc(m->context->ctx, m->pools, m->count * 4 + 16);
        if (n == 0) {
            hgPoolDestroyPool(m, p);
            return 0;
        }
        m->pools = n;
        m->capacity += 4;
    }
    for (i = 0; i < m->count; i++)
        if (m->pools[i]->w * m->pools[i]->h >= area)
            break;
    if (i < m->count)
        memmove(&m->pools[i + 1], &m->pools[i], (m->count - i) * 4);
    m->pools[i] = p;
    m->count++;
    return 1;
}
