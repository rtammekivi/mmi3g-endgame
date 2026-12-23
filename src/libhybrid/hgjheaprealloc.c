#include <string.h>

typedef struct HGPool {
    int unk00[4];
    short cells;
} HGPool;

typedef struct HGBlock {
    struct HGBlock *next;
    int link;
} HGBlock;

extern void *hgHeapAlloc(void *heap, unsigned int size) __asm__("FUN_00041268");
extern void hgHeapFree(void *heap, void *p) __asm__("FUN_00041778");

static __inline__ HGPool *hgBlockPool(const int *link)
{
    return (HGPool *)(*link & -4);
}

static __inline__ unsigned int hgBlockSpan(void *p)
{
    HGBlock *b = (HGBlock *)p - 1;

    if ((b->link & 3) == 3)
        return (hgBlockPool((int *)p - 1)->cells + 1) << 4;
    return (char *)b->next - (char *)b;
}

void *hgHeapRealloc(void *heap, void *p, unsigned int size)
{
    void *n = 0;
    HGBlock *b;
    unsigned int cap;

    if (p == 0)
        return hgHeapAlloc(heap, size);
    if (size != 0) {
        b = (HGBlock *)p - 1;
        cap = hgBlockSpan(p);
        if ((b->link & 3) == 3) {
            if (cap == ((size + 19) & -16))
                return p;
            cap -= 4;
        } else {
            cap -= 8;
            if (cap == size)
                return p;
        }
        n = hgHeapAlloc(heap, size);
        if (n == 0)
            return size > cap ? 0 : p;
        if (cap != 0)
            memcpy(n, p, size > cap ? cap : size);
    }
    hgHeapFree(heap, p);
    return n;
}
