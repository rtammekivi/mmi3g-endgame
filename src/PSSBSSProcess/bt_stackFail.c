/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

void bt_stackFail(int status) __asm__("FUN_081ea700");

void bt_stackFail(int status)
{
    struct bt_coreEv e;
    struct dl *m;

    if (bt_coreState != 1)
        return;
    if (status == 0) {
        if (bt_corePendQ.next != &bt_corePendQ)
            do {
                m = dl_removeHead(&bt_corePendQ);
                dl_insertTail(&bt_corePendQ - 1, m);
            } while (bt_corePendQ.next != &bt_corePendQ);
        bt_coreState = 4;
    }
    e.status = status;
    bt_coreNotify(6, &e);
}
