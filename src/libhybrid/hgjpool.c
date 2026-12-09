#include <string.h>

typedef struct HGPoolNode {
    int unk00;
    struct HGPoolNode *next;
    void *mem;
} HGPoolNode;

typedef struct HGPool {
    void *(*alloc)(int size);
    void *unk04;
    void (*free)(void *p);
    void *ctx;
    int unk10;
    int unk14;
    void (*free2)(void *ctx, void *p);
    HGPoolNode *nodes;
    int unk20;
    int size;
    char pad[0x14c - 0x28];
} HGPool;

static __inline__ int hgIsNull(void *p)
{
    return p == 0;
}

void hgHeapClear(HGPool *h)
{
    int n = sizeof(HGPool);

    memset(h, 0, n);
    h->size = n;
    h->unk20 = n;
}

HGPool *hgHeapCreate(void *(*alloc)(int), void *a, void (*free)(void *))
{
    HGPool *h;

    if (hgIsNull(alloc) | hgIsNull(free))
        return 0;
    h = alloc(sizeof(HGPool));
    if (h == 0)
        return 0;
    hgHeapClear(h);
    h->alloc = alloc;
    h->unk04 = a;
    h->free = free;
    return h;
}

int hgHeapDestroy(HGPool *h)
{
    HGPoolNode *n = h->nodes;
    int r = h->size != sizeof(HGPool);

    while (n != 0) {
        HGPoolNode *next = n->next;

        if (h->free != 0)
            h->free(n->mem);
        else
            h->free2(h->ctx, n->mem);
        n = next;
    }
    if (h->free != 0)
        h->free(h);
    else
        h->free2(h->ctx, h);
    return r;
}
