/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_regSetMask(struct bt_reg *r, unsigned short mask) __asm__("FUN_081eff24");

int bt_regSetMask(struct bt_reg *r, unsigned short mask)
{
    if (r == 0 || !dl_contains(&bt_glob.hq[0], &r->dl))
        return 1;
    r->mask = mask;
    return 0;
}
