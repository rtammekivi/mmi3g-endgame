/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-if-conversion */
#include "btstack.h"

void bt_poolFree(struct bt_pbuf *b) __asm__("FUN_0822788c");

static inline void bt_poolPut(struct dl *q, struct dl *e)
{
    if (dl_contains(q, e) == 0)
        dl_insertTail(q, e);
}

void bt_poolFree(struct bt_pbuf *b)
{
    struct dl *q;
    struct dl *e = &b->dl;

    if (b->flags & 8)
        q = &bt_glob.bufq[0];
    else if (b->flags & 4)
        q = &bt_glob.bufq[1];
    else
        goto other;
    if (dl_contains(q, &b->dl) == 0)
        dl_insertTail(q, &b->dl);
    return;
other:
    if (b->flags & 2)
        bt_poolPut(&bt_glob.bufq[2], e);
}
