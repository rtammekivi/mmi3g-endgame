/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_lnkSetReg(struct bt_lnk *l, struct bt_reg *r) __asm__("FUN_081f27ec");

int bt_lnkSetReg(struct bt_lnk *l, struct bt_reg *r)
{
    if (r == 0 || (r->cb == 0 | l == 0))
        return 18;
    if (l->reg)
        return 11;
    l->reg = r;
    return 0;
}
