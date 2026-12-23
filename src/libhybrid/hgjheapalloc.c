typedef struct HGChunk {
    struct HGChunk *next;
    unsigned int link;
    struct HGChunk *prevFree;
    struct HGChunk *nextFree;
} HGChunk;

typedef struct HGCell {
    unsigned int page;
    struct HGCell *next;
} HGCell;

typedef struct HGPage {
    struct HGPage *prev;
    struct HGPage *next;
    HGCell *free;
    struct HGPool *pool;
    short index;
    short used;
    int unk14[2];
} HGPage;

typedef struct HGRegion {
    struct HGRegion *prev;
    struct HGRegion *next;
    void *mem;
    unsigned int size;
} HGRegion;

typedef struct HGPool {
    void *(*alloc)(unsigned int size);
    int unk04;
    void (*free)(void *p);
    void *owner;
    void *(*ownerAlloc)(void *owner, unsigned int size);
    int unk14;
    void (*ownerFree)(void *owner, void *p);
    HGRegion *regions;
    unsigned int total;
    unsigned int used;
    unsigned int mask;
    HGChunk *bins[32];
    HGPage *pages[32];
    unsigned char age[32];
} HGPool;

extern const unsigned char hgPoolBins[192] __asm__("d_00049bc0") __attribute__((visibility("hidden")));

void *hgHeapAlloc(HGPool *h, int size);
void hgHeapFree(HGPool *h, void *p);

static __inline__ int hgLeadingZeros(unsigned int x)
{
    int n = 0;

    if (x <= 0xffff)
        n = 16;
    else
        x >>= 16;
    if (x <= 0xff)
        n += 8;
    else
        x >>= 8;
    if (x <= 15)
        n += 4;
    else
        x >>= 4;
    if (x <= 3)
        n += 2;
    else
        x >>= 2;
    n += 2 >> x;
    return n;
}

static __inline__ HGPage *hgChunkPage(const unsigned int *link)
{
    return (HGPage *)(*link & -4);
}

static __inline__ unsigned int hgChunkSize(HGChunk *c)
{
    if ((c->link & 3) == 3)
        return (hgChunkPage(&c->link)->index + 1) << 4;
    return (char *)c->next - (char *)c;
}

static __inline__ int hgPoolBin(unsigned int size)
{
    if (size < 528)
        return 31;
    size = (size - 528) >> 8;
    if (size > 191)
        return 0;
    return hgPoolBins[size];
}

static __inline__ void hgPoolUnlink(HGPool *h, HGChunk *c)
{
    HGChunk *prev = c->prevFree;
    HGChunk *next = c->nextFree;

    if (prev != 0) {
        prev->nextFree = next;
    } else {
        int bin = hgPoolBin(hgChunkSize(c));

        h->bins[bin] = next;
        if (next == 0)
            h->mask &= ~(1 << bin);
    }
    if (next != 0)
        next->prevFree = prev;
}

static __inline__ void hgPoolLink(HGPool *h, HGChunk *c)
{
    int bin = hgPoolBin(hgChunkSize(c));
    HGChunk *next = h->bins[bin];

    h->bins[bin] = c;
    h->mask |= 1 << bin;
    c->nextFree = next;
    c->prevFree = 0;
    if (next != 0)
        next->prevFree = c;
}

static __inline__ HGChunk *hgPoolFind(HGPool *h, unsigned int mask, unsigned int size)
{
    HGChunk *best = 0;

    while (mask != 0) {
        unsigned int bestSize = 0x7fffffff;
        int bin = 31 - hgLeadingZeros(mask);
        HGChunk *c = h->bins[bin];

        mask &= ~(1 << bin);
        do {
            unsigned int s = hgChunkSize(c);

            if (s >= size && s < bestSize) {
                best = c;
                bestSize = s;
                if (s < size + 16)
                    return c;
            }
            c = c->nextFree;
        } while (c != 0);
        if (best != 0)
            break;
    }
    return best;
}

static __inline__ int hgPoolGrow(HGPool *h, unsigned int size) __attribute__((always_inline));

static __inline__ int hgPoolGrow(HGPool *h, unsigned int size)
{
    char *mem;
    HGRegion *r, *next;
    HGChunk *first, *last, *c;
    unsigned int len;

    mem = h->alloc != 0 ? h->alloc(size) : h->ownerAlloc(h->owner, size);
    if (mem == 0)
        return 0;
    r = (HGRegion *)((int)(mem + 15) & -16);
    first = (HGChunk *)(r + 1);
    len = (mem + size - (char *)first) & -16;
    next = h->regions;
    r->mem = mem;
    r->size = size;
    r->prev = 0;
    r->next = next;
    if (next != 0)
        next->prev = r;
    h->regions = r;
    h->total += size;
    last = (HGChunk *)((char *)first + len - 8);
    c = (HGChunk *)((char *)first + 8);
    first->next = c;
    first->link = 2;
    last->next = 0;
    last->link = (unsigned int)c + 2;
    c->next = last;
    c->link = (unsigned int)first;
    hgPoolLink(h, c);
    return 1;
}

static __inline__ void hgPoolShrink(HGPool *h, HGChunk *c)
{
    HGRegion *r = (HGRegion *)((char *)c - 24);
    HGRegion *rp = r->prev;
    HGRegion *rn = r->next;

    h->total -= r->size;
    hgPoolUnlink(h, c);
    if (rp != 0)
        rp->next = rn;
    else
        h->regions = rn;
    if (rn != 0)
        rn->prev = rp;
    if (h->free != 0)
        h->free(r->mem);
    else
        h->ownerFree(h->owner, r->mem);
}

static __inline__ unsigned int hgMin(unsigned int a, unsigned int b)
{
    if (a > b)
        a = b;
    return a;
}

static __inline__ unsigned int hgPoolSpan(unsigned int size)
{
    return (size + 23) & -16;
}

static __inline__ unsigned int hgMax(unsigned int a, unsigned int b)
{
    if (a < b)
        a = b;
    return a;
}

void *hgHeapAlloc(HGPool *h, int size)
{
    int tries;

    if (size < 0)
        return 0;
    for (tries = 0; tries <= 1; tries++) {
        unsigned int cellSize = (size + 19) & -16;
        unsigned int units = cellSize >> 4;
        unsigned int need, bit, grow;
        HGChunk *c;
        int i;

        if (units <= 32 && tries == 0) {
            int index = units - 1;
            HGPage *page = h->pages[index];
            int age = h->age[index];

            if (age < 15)
                h->age[index] = age + 1;
            if (page == 0 && age == 15) {
                page = hgHeapAlloc(h, 2084);
                if (page != 0) {
                    HGCell *cell = (HGCell *)(page + 1);
                    register char *end __asm__("r4") = (char *)cell + 2048;
                    register unsigned int tag __asm__("r5");
                    register unsigned int step __asm__("r6");

                    h->pages[index] = page;
                    page->pool = h;
                    page->index = index;
                    page->free = cell;
                    page->prev = 0;
                    page->next = 0;
                    page->used = 0;
                    tag = (unsigned int)page + 3;
                    step = cellSize * 2;
                    for (;;) {
                        cell->page = tag;
                        if ((char *)cell + step > end) {
                            cell->next = 0;
                            break;
                        }
                        cell->next = (HGCell *)((char *)cell + cellSize);
                        cell = cell->next;
                    }
                }
            }
            if (page != 0) {
                HGCell *cell = page->free;
                register HGCell *next __asm__("r6") = cell->next;

                page->free = next;
                page->used++;
                if (next == 0) {
                    register HGPage *n __asm__("r3") = page->next;

                    h->pages[index] = n;
                    if (n != 0)
                        n->prev = (HGPage *)next;
                    page->prev = 0;
                    page->next = 0;
                }
                return &cell->next;
            }
        }
        need = hgPoolSpan(size);
        bit = 1 << hgPoolBin(need);
        bit = h->mask & (bit * 2 - 1);
        c = hgPoolFind(h, bit, need);
        if (c != 0) {
            HGChunk *r;
            unsigned int rest;

            hgPoolUnlink(h, c);
            rest = hgChunkSize(c) - need;
            if (rest <= 15) {
                h->used += hgChunkSize(c);
                c->link = (c->link & -4) + 1;
                return &c->prevFree;
            } else {
                HGChunk *next;

                r = (HGChunk *)((char *)c + rest);
                next = c->next;
                r->next = next;
                r->link = (unsigned int)c + 1;
                next->link = (next->link & 3) + (unsigned int)r;
                c->next = r;
                h->used += hgChunkSize(r);
                hgPoolLink(h, c);
                return &r->prevFree;
            }
        }
        grow = hgPoolSpan(size) + 64;
        for (i = 0; i <= 1; i++) {
            unsigned int want;

            if (i == 0) {
                unsigned int least = grow;
                unsigned int used = h->used;

                if (used > 0x10880)
                    used = 0x10880;
                if (least < 2116)
                    least = 2116;
                want = hgMax(used, least);
            } else {
                want = grow;
            }
            if (hgPoolGrow(h, want))
                break;
        }
        if (i == 2)
            break;
    }
    return 0;
}

void hgHeapFree(HGPool *h, void *p)
{
    HGChunk *b;

    if (p == 0)
        return;
    b = (HGChunk *)((char *)p - 8);
    if ((b->link & 3) == 3) {
        HGCell *cell = (HGCell *)((char *)p - 4);
        HGPage *page = (HGPage *)(cell->page & -4);
        int index = page->index;

        if (--page->used == 0) {
            HGPage *prev = page->prev;
            HGPage *next = page->next;

            if (prev != 0) {
                prev->next = next;
            } else {
                h->pages[index] = next;
                if (next == 0)
                    h->age[index] = 0;
            }
            if (next != 0)
                next->prev = prev;
            hgHeapFree(h, page);
        } else {
            if (page->free == 0) {
                HGPage *next = h->pages[index];

                h->pages[index] = page;
                page->prev = 0;
                page->next = next;
                if (next != 0)
                    next->prev = page;
            }
            cell->next = page->free;
            page->free = cell;
        }
    } else {
        HGChunk *c = b;
        HGChunk *prev = (HGChunk *)(c->link & -4);
        HGChunk *next = c->next;
        HGChunk *n;

        h->used -= hgChunkSize(c);
        n = next;
        if ((next->link & 3) == 0) {
            next = next->next;
            hgPoolUnlink(h, n);
        }
        if ((prev->link & 3) == 0) {
            hgPoolUnlink(h, prev);
            prev->next = next;
            c = prev;
        } else {
            c->next = next;
            c->link = (unsigned int)prev;
            prev->next = c;
        }
        next->link = (next->link & 3) + (unsigned int)c;
        hgPoolLink(h, c);
        if ((((HGChunk *)(c->link & -4))->link & 3) == 2 && (c->next->link & 3) == 2) {
            hgPoolShrink(h, c);
        }
    }
}
