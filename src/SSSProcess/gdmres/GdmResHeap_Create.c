/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResHeap *GdmResHeap_Create(int size, int grow)
{
    struct GdmResHeap *heap;

    heap = GdmRes_calloc(size, 1);
    if (heap == 0)
        return 0;
    heap->data = (char *)(heap + 1);
    heap->size = size - sizeof(*heap);
    heap->blockSize = size;
    heap->grow = grow;
    heap->next = 0;
    heap->used = 0;
    return heap;
}
