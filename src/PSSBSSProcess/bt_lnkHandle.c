/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

unsigned short bt_lnkHandle(struct bt_lnk *l) __asm__("FUN_081f1208");

unsigned short bt_lnkHandle(struct bt_lnk *l)
{
    return l->handle;
}
