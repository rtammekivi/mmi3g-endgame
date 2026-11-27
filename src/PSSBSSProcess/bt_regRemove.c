/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_regRemove(struct bt_reg *r) __asm__("FUN_081efef0");

int bt_regRemove(struct bt_reg *r)
{
    if (r)
        dl_contains(&bt_glob.hq[0], &r->dl);
    dl_unlink(&r->dl);
    return 0;
}
