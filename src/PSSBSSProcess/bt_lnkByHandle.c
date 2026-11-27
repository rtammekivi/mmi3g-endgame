/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_lnk *bt_lnkByHandle(unsigned short h) __asm__("FUN_081ee118");

struct bt_lnk *bt_lnkByHandle(unsigned short h)
{
    unsigned int i;

    for (i = 0; i < 7; i++)
        if (bt_glob.lnk[i].used && bt_glob.lnk[i].handle == h)
            return &bt_glob.lnk[i];
    return 0;
}
