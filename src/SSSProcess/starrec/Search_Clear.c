/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

void Search_Clear(struct Search *search)
{
    int i = search->count;
    struct HashItem *item;

    while (--i >= 0) {
        for (item = search->table[i]; item != 0; item = item->next)
            HashItem_FreeData(item->data);
        search->table[i] = 0;
    }
    mempool_clear(search->pool);
    mempool_clear(search->pool2);
    Search_ResetScores(search);
}

