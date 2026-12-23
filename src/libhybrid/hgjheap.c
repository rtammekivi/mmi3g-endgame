#include <string.h>

typedef struct HGHeapRun {
    struct HGHeapRun *prev;
    struct HGHeapRun *next;
    int unk08;
    int addr;
    int len;
} HGHeapRun;

typedef struct HGHeapNode {
    struct HGHeapNode *prev;
    struct HGHeapNode *next;
    struct HGHeapNode *chain;
    int unk0c;
    int unk10;
    int unk14;
    int keyLength;
    int key;
} HGHeapNode;

typedef struct HGHeap {
    HGHeapNode *nodes0;
    char *pool;
    HGHeapNode *nodes;
    HGHeapRun *active;
    HGHeapRun *spare;
    HGHeapNode *buckets[64];
    char pad[0x124 - 0x114];
    int unk124;
    int unk128;
    int cellSize;
    int unk130;
    int unk134;
} HGHeap;

int hgHeapField134(HGHeap *h)
{
    return h ? h->unk134 : 0;
}

int hgHeapField130(HGHeap *h)
{
    return h ? h->unk130 : 0;
}

int hgHeapCellSize(HGHeap *h)
{
    return h ? h->cellSize : 0;
}

HGHeapRun *hgHeapCell(HGHeap *h, int i)
{
    int s = (h->cellSize + 34) & -4;

    return (HGHeapRun *)(i * s + (int)h->pool);
}

void hgHeapRunMove(HGHeapRun *n, HGHeapRun **dst, HGHeapRun **src)
{
    if (n->prev != 0)
        n->prev->next = n->next;
    else
        *src = n->next;
    if (n->next != 0)
        n->next->prev = n->prev;
    n->prev = 0;
    n->next = *dst;
    if (n->next != 0)
        n->next->prev = n;
    *dst = n;
}

void hgHeapRunMerge(HGHeap *h, HGHeapRun *a)
{
    int i;

    for (i = 0; i <= 1; i++) {
        HGHeapRun *b = h->active;

        while (b != 0) {
            if (b != a) {
                if (b->addr == a->addr + a->len) {
                    a->len = b->len + a->len;
                    hgHeapRunMove(b, &h->spare, &h->active);
                    break;
                }
                if (a->addr == b->addr + b->len) {
                    b->len = a->len + b->len;
                    hgHeapRunMove(a, &h->spare, &h->active);
                    a = b;
                    break;
                }
            }
            b = b->next;
        }
    }
}

static __inline__ int hgHeapHash(const int *key, int n)
{
    int v;

    if (n > 4) {
        v = *key;
        return v ^ ((v << 5) | ((unsigned int)v >> 27)) ^ ((v << 9) | ((unsigned int)v >> 23));
    }
    return *(const signed char *)key;
}

static __inline__ void hgHeapLink(HGHeapNode **t, HGHeapNode *n)
{
    int i = hgHeapHash(&n->key, n->keyLength) & 63;

    n->chain = t[i];
    t[i] = n;
}

void hgHeapRehash(HGHeap *h)
{
    HGHeapNode **t = h->buckets;
    HGHeapNode *n;

    memset(t, 0, sizeof h->buckets);
    for (n = h->nodes; n != 0; n = n->next)
        hgHeapLink(t, n);
}
