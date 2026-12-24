/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

static inline void GdmResPool_AddBlock(struct GdmResPool *pool, struct GdmResItem *block)
{
    struct GdmResItem *item;
    unsigned int i;
    unsigned int n;

    block->next = pool->blocks;
    pool->blocks = block;
    block++;
    item = block;
    n = pool->count - 1;
    for (i = 0; i < n; i++) {
        item->next = (struct GdmResItem *)((char *)item + pool->size);
        item = item->next;
    }
    item->next = 0;
    pool->free = block;
}

int GdmResPool_Grow(struct GdmRes *res, struct GdmResPool *pool)
{
    struct GdmResItem *block;

    block = GdmResHeap_Alloc(res->heap, pool->count * pool->size + sizeof(*block), 0);
    if (block == 0)
        return 0;
    GdmResPool_AddBlock(pool, block);
    return 1;
}
