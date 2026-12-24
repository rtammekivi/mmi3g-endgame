#include <string.h>

typedef struct HGHeapNode {
    struct HGHeapNode *prev;
    struct HGHeapNode *next;
    struct HGHeapNode *chain;
    int addr;
    int len;
    unsigned int stamp;
    int keyLength;
    int key;
} HGHeapNode;

typedef struct HGHeap {
    char *base;
    char *pool;
    HGHeapNode *nodes;
    HGHeapNode *active;
    HGHeapNode *spare;
    HGHeapNode *buckets[64];
    void *alloc;
    void *free;
    void (*moved)(char *p, int n);
    int clock;
    int size;
    int count;
    int cellSize;
    int hits;
    int lookups;
    int allocs;
    int compactions;
} HGHeap;

typedef struct HGHeapResult {
    char *p;
    int moved;
} HGHeapResult;

extern void hgHeapRunMove(HGHeapNode *n, HGHeapNode **dst, HGHeapNode **src);
extern void hgHeapRunMerge(HGHeap *h, HGHeapNode *a);
extern HGHeapNode *hgHeapFindRun(HGHeap *h, int size);
extern void hgHeapRehash(HGHeap *h);

static __inline__ int hgHeapMix(int v)
{
    return v ^ ((v << 5) | ((unsigned int)v >> 27)) ^ ((v << 9) | ((unsigned int)v >> 23));
}

static __inline__ int hgHeapHash(const int *key, int n)
{
    if (n > 4)
        return hgHeapMix(*key);
    return *(const signed char *)key;
}
static __inline__ void hgHeapLink(HGHeapNode **t, HGHeapNode *n)
{
    int i = hgHeapHash(&n->key, n->keyLength) & 63;

    n->chain = t[i];
    t[i] = n;
}

static __inline__ HGHeapNode *hgHeapOldest(HGHeap *h)
{
    HGHeapNode *first = h->nodes;
    HGHeapNode *best;
    HGHeapNode *n;

    if (first == 0)
        return 0;
    best = first;
    for (n = first->next; n != 0; n = n->next)
        if (n->stamp < best->stamp)
            best = n;
    return best;
}

static __inline__ void hgHeapEvict(HGHeap *h, HGHeapNode *n)
{
    if (n->len == 0) {
        hgHeapRunMove(n, &h->spare, &h->nodes);
    } else {
        hgHeapRunMove(n, &h->active, &h->nodes);
        hgHeapRunMerge(h, n);
    }
}

static __inline__ int hgHeapFree(HGHeap *h)
{
    HGHeapNode *r;
    int total = 0;

    for (r = h->active; r != 0; r = r->next)
        total += r->len;
    return total;
}

static __inline__ void hgHeapCompact(HGHeap *h)
{
    while (h->active->next != 0) {
        HGHeapNode *lo;
        HGHeapNode *n;
        char *dst;

        if (h->active->addr < h->active->next->addr)
            lo = h->active;
        else
            lo = h->active->next;
        for (n = h->nodes; n != 0; n = n->next)
            if (n->addr == lo->addr + lo->len)
                break;
        dst = h->base + lo->addr;
        memmove(dst, h->base + n->addr, n->len);
        h->moved(dst, n->len);
        n->addr = lo->addr;
        lo->addr = n->addr + n->len;
        hgHeapRunMerge(h, lo);
    }
    h->compactions++;
}

HGHeapResult hgHeapAdd(HGHeap *h, const void *data, int size, const void *key, int keyLength)
{
    HGHeapResult r;
    HGHeapNode *run;
    int moved = 0;

    r.p = 0;
    r.moved = 0;
    if (size > h->size || h->count <= 1)
        return r;
    h->allocs++;
    for (;;) {
        if (hgHeapFree(h) >= size && h->spare != 0 && h->active != 0)
            break;
        HGHeapNode *old = hgHeapOldest(h);

        hgHeapEvict(h, old);
        moved = 1;
    }
    run = hgHeapFindRun(h, size);
    if (run == 0) {
        moved = 1;
        hgHeapCompact(h);
        run = hgHeapFindRun(h, size);
    }
    r.moved = moved;
    if (moved)
        hgHeapRehash(h);
    {
        HGHeapNode *e = h->spare;
        int rest = run->len - size;
        char *p = h->base + run->addr + rest;

        e->stamp = ++h->clock;
        e->addr = run->addr + rest;
        e->len = size;
        memcpy(p, data, size);
        e->keyLength = keyLength;
        memcpy(&e->key, key, keyLength);
        hgHeapRunMove(e, &h->nodes, &h->spare);
        run->len = rest;
        if (rest == 0)
            hgHeapRunMove(run, &h->spare, &h->active);
        h->moved(p, size);
        hgHeapLink(h->buckets, e);
        r.p = p;
    }
    return r;
}
