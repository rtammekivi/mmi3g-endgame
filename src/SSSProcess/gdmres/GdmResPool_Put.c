/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmResPool_Put(struct GdmResPool *pool, void *item)
{
    char **ref = item;
    struct GdmResItem *it = (struct GdmResItem *)*ref;

    it->next = pool->free;
    pool->free = it;
    *ref = 0;
}
