#include <string.h>

typedef struct HGHeapRun HGHeapRun;

typedef struct HGHeapNode {
    struct HGHeapNode *prev;
    struct HGHeapNode *next;
    struct HGHeapNode *chain;
    int addr;
    int unk10;
    int stamp;
    int keyLength;
    int key;
} HGHeapNode;

typedef struct HGHeap {
    char *base;
    char *pool;
    HGHeapNode *nodes;
    HGHeapRun *active;
    HGHeapRun *spare;
    HGHeapNode *buckets[64];
    char pad114[0x120 - 0x114];
    int clock;
    int size;
    int count;
    int cellSize;
    int hits;
    int lookups;
} HGHeap;

static __inline__ int hgHeapHash(const int *key, int n)
{
    int v;

    if (n > 4) {
        v = *key;
        return v ^ ((v << 5) | ((unsigned int)v >> 27)) ^ ((v << 9) | ((unsigned int)v >> 23));
    }
    return *(const signed char *)key;
}

static __inline__ int hgHeapKeyEqual(const int *a, int an, const int *b, int bn)
{
    if (an != bn)
        return 0;
    return memcmp(a, b, an) == 0;
}

char *hgHeapFind(HGHeap *h, const int *key, int n)
{
    HGHeapNode *e;

    h->lookups++;
    for (e = h->buckets[hgHeapHash(key, n) & 63]; e != 0; e = e->chain) {
        if (hgHeapKeyEqual(&e->key, e->keyLength, key, n)) {
            e->stamp = ++h->clock;
            h->hits++;
            return h->base + e->addr;
        }
    }
    return 0;
}
