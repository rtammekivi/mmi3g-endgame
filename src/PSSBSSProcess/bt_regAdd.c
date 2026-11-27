/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_regAdd(struct bt_reg *r) __asm__("FUN_081efeb8");

int bt_regAdd(struct bt_reg *r)
{
    if (r == 0 || r->dl.next || r->cb == 0)
        return 1;
    dl_insertTail(&bt_glob.hq[0], &r->dl);
    return 0;
}
