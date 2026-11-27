/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_sdpRec *bt_sdpRecByMask(unsigned short m) __asm__("FUN_081f8cf8");

struct bt_sdpRec *bt_sdpRecByMask(unsigned short m)
{
    struct dl *q;

    for (q = (&bt_glob.sdp.recs)->next; q != &bt_glob.sdp.recs; q = q->next)
        if (((struct bt_sdpRec *)q)->mask & m)
            return (struct bt_sdpRec *)q;
    return 0;
}
