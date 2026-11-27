/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

struct bt_device_entry *bt_devGet(unsigned i) __asm__("FUN_081e08c8");

struct bt_device_entry *bt_devGet(unsigned i)
{
    if (i < bt_devCount)
        return &bt_devs[i];
    return 0;
}
