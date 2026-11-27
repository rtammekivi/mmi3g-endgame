/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_sdpRec *bt_sdpRecByHandle(unsigned int h) __asm__("FUN_081f8ccc");

struct bt_sdpRec *bt_sdpRecByHandle(unsigned int h)
{
    struct dl *q;

    for (q = (&bt_glob.sdp.recs)->next; q != &bt_glob.sdp.recs; q = q->next)
        if (((struct bt_sdpRec *)q)->handle == h)
            return (struct bt_sdpRec *)q;
    return 0;
}
