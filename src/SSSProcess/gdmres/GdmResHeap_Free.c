/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

static inline struct GdmResHeapEntry *GdmResHeap_Find(struct GdmResHeap *heap, void *data,
                                                      struct GdmResHeapEntry **prev)
{
    struct GdmResHeapEntry *entry = heap->used;

    *prev = 0;
    while (entry != 0) {
        if ((void *)(entry + 1) == data)
            break;
        *prev = entry;
        entry = entry->next;
    }
    return entry;
}

void GdmResHeap_Free(struct GdmResHeap *heap, void *data)
{
    void **ref = data;
    struct GdmResHeapEntry *entry = 0;
    struct GdmResHeapEntry *prev = 0;
    struct GdmResHeap *prevHeap = 0;

    while (heap != 0 && entry == 0) {
        entry = GdmResHeap_Find(heap, *ref, &prev);
        if (entry == 0) {
            prevHeap = heap;
            heap = heap->next;
        }
    }
    if (heap == 0 || entry == 0)
        return;
    if (prev != 0)
        prev->next = entry->next;
    else
        heap->used = entry->next;
    if (heap->used == 0 && prevHeap != 0) {
        prevHeap->next = heap->next;
        GdmRes_free(heap);
    }
    *ref = 0;
}
