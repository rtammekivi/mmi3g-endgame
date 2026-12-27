/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

static inline struct GdmResHeapEntry *GdmResHeap_FindFree(struct GdmResHeap *heap, int need, int *found)
{
    int size;
    int gap;
    char *data;
    char *p;
    struct GdmResHeapEntry *best;
    struct GdmResHeapEntry *entry;

    if (found == 0)
        return 0;
    size = heap->size;
    data = heap->data;
    entry = heap->used;
    p = data;
    best = 0;
    *found = -1;
    if (entry == 0) {
        if (need <= size) {
            *found = size;
            return (struct GdmResHeapEntry *)p;
        }
        return 0;
    } else {
        while (p < data + size) {
            gap = (char *)entry - p;
            if (gap == need) {
                *found = gap;
                return (struct GdmResHeapEntry *)p;
            }
            if (gap > need && (*found < 0 || gap < *found)) {
                *found = gap;
                best = (struct GdmResHeapEntry *)p;
            }
            if ((char *)entry >= data + size) {
                p = (char *)entry;
            } else {
                p = (char *)entry + entry->size;
                if ((entry = entry->next) == 0)
                    entry = (struct GdmResHeapEntry *)(data + size);
            }
        }
    }
    return best;
}

static inline void GdmResHeap_Link(struct GdmResHeap *heap, struct GdmResHeapEntry *entry)
{
    struct GdmResHeapEntry *p;

    if (entry == 0)
        return;
    if (heap->used == 0) {
        heap->used = entry;
        entry->next = 0;
    } else if (entry < heap->used) {
        entry->next = heap->used;
        heap->used = entry;
    } else {
        p = heap->used;
        for (; p->next != 0 && p->next < entry; p = p->next)
            ;
        entry->next = p->next;
        p->next = entry;
    }
}

static inline void *GdmResHeap_AllocEntry(struct GdmResHeap *heap, int size, void *owner)
{
    unsigned int need = ((size + 11U) / 4) * 4 + 4;
    struct GdmResHeap *bestHeap = 0;
    struct GdmResHeapEntry *best = 0;
    int bestSize = -1;
    int found = 0;
    struct GdmResHeap *cur = heap;
    struct GdmResHeapEntry *entry;

    while (cur != 0 && bestSize != need) {
        entry = GdmResHeap_FindFree(cur, need, &found);
        if (entry != 0) {
            if (found == need) {
                bestHeap = cur;
                best = entry;
                bestSize = need;
            }
            if (found < bestSize || best == 0) {
                best = entry;
                bestHeap = cur;
                bestSize = found;
            }
        }
        cur = cur->next;
    }
    if (best == 0) {
        if (need + 16 > heap->grow) {
            if (heap->grow == 0)
                return 0;
            if ((cur = GdmRes_calloc(need + 16, 1)) == 0)
                return 0;
            cur->size = need;
        } else {
            if (heap->grow == 0)
                return 0;
            if ((cur = GdmRes_calloc(heap->grow, 1)) == 0)
                return 0;
            cur->size = heap->grow - 16;
        }
        cur->data = (char *)cur + 16;
        entry = (struct GdmResHeapEntry *)((char *)cur + 16);
        cur->used = 0;
        cur->next = 0;
        bestHeap = cur;
        best = entry;
        for (cur = heap; cur->next != 0; cur = cur->next)
            ;
        cur->next = bestHeap;
    }
    best->size = need;
    best->owner = owner;
    GdmResHeap_Link(bestHeap, best);
    return best + 1;
}

void *GdmResHeap_Alloc(struct GdmResHeap *heap, int size, void *owner)
{
    void *data = GdmResHeap_AllocEntry(heap, size, owner);

    if (data != 0)
        GdmRes_memset(data, 0, size);
    return data;
}
