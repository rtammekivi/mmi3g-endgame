/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmResHeap_Destroy(struct GdmResHeap *heap)
{
    struct GdmResHeap *first = heap;
    struct GdmResHeap *prev = 0;

    while (first->next != 0) {
        if (heap->next != 0) {
            prev = heap;
            heap = heap->next;
        } else {
            GdmRes_free(heap);
            if (prev != 0)
                prev->next = 0;
            heap = first;
        }
    }
    GdmRes_free(first);
}
