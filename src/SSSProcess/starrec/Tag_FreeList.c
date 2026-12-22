/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

void Tag_FreeList(struct Chart *chart, struct Tag *tag)
{
    struct Tag *old;

    while (tag != 0) {
        if (tag->type == 4 || tag->type == 5)
            Tag_FreeList(chart, tag->u.child);
        old = tag;
        tag = tag->next;
        mempool_free(chart->tagPool, old);
    }
}
