/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResBits *GdmResBits_Create(struct GdmRes *res, unsigned int size)
{
    unsigned int words = (size + 31) >> 5;
    struct GdmResBits *bits;

    bits = GdmResHeap_Alloc(res->heap, words * sizeof(int) + 8, 0);
    if (bits == 0)
        return 0;
    bits->words = words;
    bits->size = size;
    return bits;
}
