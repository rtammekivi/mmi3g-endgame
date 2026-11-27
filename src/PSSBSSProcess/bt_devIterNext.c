/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

struct bt_device_entry *bt_devIterNext(void) __asm__("FUN_081e0840");

struct bt_device_entry *bt_devIterNext(void)
{
    struct bt_device_entry *ret = 0;

    if (bt_devIter < 40) {
        ret = &bt_devs[bt_devIter++];
        for (; bt_devIter < 40 && (bt_devs[bt_devIter].state - 1 > 1 || bt_devs[bt_devIter].f12c == 1); bt_devIter++)
            ;
    }
    return ret;
}
