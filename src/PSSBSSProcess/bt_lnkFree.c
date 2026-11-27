/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_lnkFree(struct bt_lnk *l) __asm__("FUN_081ee104");

void bt_lnkFree(struct bt_lnk *l)
{
    l->used = 0;
}
