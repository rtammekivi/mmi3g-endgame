/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_lnk *bt_lnkAt(unsigned int i) __asm__("FUN_081ef41c");

struct bt_lnk *bt_lnkAt(unsigned int i)
{
    if (i > 6)
        return 0;
    return &bt_glob.lnk[i];
}
