/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void Search_Free(struct Search *search)
{
    if (search != 0) {
        if (search->records != 0)
            Search_FreeTables(search);
        Search_Clear(search);
        if (search->pool != 0) {
            mempool_freepool(search->pool);
            search->pool = 0;
        }
        if (search->pool2 != 0) {
            mempool_freepool(search->pool2);
            search->pool2 = 0;
        }
        if (search->table != 0) {
            internStarRec_PAL_free(search->table);
            search->table = 0;
            search->count = 0;
        }
        Search_FreeNodes(search);
        Search_FreeScores(search);
        LIST_FREE(search);
    }
}

