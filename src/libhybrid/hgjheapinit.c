#include <string.h>

typedef struct HGHeapRun {
    struct HGHeapRun *prev;
    struct HGHeapRun *next;
    int unk08;
    int addr;
    int len;
} HGHeapRun;

typedef struct HGHeapNode HGHeapNode;

typedef void *(*HGHeapAlloc)(int size);

typedef struct HGHeap {
    void *owner;
    char *pool;
    HGHeapNode *nodes;
    HGHeapRun *active;
    HGHeapRun *spare;
    HGHeapNode *buckets[64];
    HGHeapAlloc alloc;
    void *free;
    void *user;
    char pad120[4];
    int size;
    int count;
    int cellSize;
    int unk130;
    int unk134;
    int unk138;
    int unk13c;
} HGHeap;

extern HGHeapRun *hgHeapCell(HGHeap *h, int i);

int hgHeapInit(HGHeap *h, HGHeapAlloc alloc, void *free, void *user, void *owner, int size, int count, int cellSize)
{
    char *pool;
    int i;

    memset(h, 0, sizeof *h);
    if (count > 0) {
        pool = alloc(((cellSize + 34) & -4) * count);
        if (pool == 0)
            return 0;
        memset(pool, 0, ((cellSize + 34) & -4) * count);
        h->alloc = alloc;
        h->free = free;
        h->user = user;
        h->owner = owner;
        h->pool = pool;
        h->size = size;
        h->cellSize = cellSize;
        h->count = count;
        h->active = (HGHeapRun *)pool;
        h->active->len = size;
        if (count > 1) {
            h->spare = hgHeapCell(h, 1);
            for (i = 1; i < count - 1; i++) {
                HGHeapRun *c = hgHeapCell(h, i);

                c->next = hgHeapCell(h, i + 1);
            }
        }
    }
    return 1;
}
