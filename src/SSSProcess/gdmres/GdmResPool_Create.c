/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResPool *GdmResPool_Create(struct GdmRes *res, int size, int count, int blocks)
{
    struct GdmResPool *pool;
    int i;

    pool = GdmResHeap_Alloc(res->heap, sizeof(*pool), 0);
    if (pool == 0)
        return 0;
    pool->blocks = 0;
    pool->free = 0;
    pool->size = size;
    pool->count = count;
    for (i = 0; i < blocks; i++) {
        if (GdmResPool_Grow(res, pool) == 0) {
            res->error = 1;
            return 0;
        }
    }
    return pool;
}
