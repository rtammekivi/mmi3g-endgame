/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct Block *Block_Create(int cap, int id, int width, struct Block *next)
{
    struct Block *block;

    block = internStarRec_PAL_calloc(1, sizeof(struct Block));
    if (block != 0) {
        block->sizes = internStarRec_PAL_calloc(cap, 1);
        block->keys = internStarRec_PAL_calloc(cap * width, sizeof(short));
        block->values = internStarRec_PAL_calloc(cap * width, sizeof(int));
        block->cap = cap;
        block->id = id;
        block->width = width;
        block->next = next;
        if (block->sizes == 0 || block->keys == 0 || block->values == 0)
            Block_Free(&block);
    }
    return block;
}

