/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_lnkClearReg(struct bt_lnk *l, struct bt_reg *r) __asm__("FUN_081f2820");

int bt_lnkClearReg(struct bt_lnk *l, struct bt_reg *r)
{
    if (r == 0 || (r->cb == 0 | l == 0))
        return 18;
    if (l->reg == 0 || l->reg != r)
        return 18;
    l->reg = 0;
    return 0;
}
