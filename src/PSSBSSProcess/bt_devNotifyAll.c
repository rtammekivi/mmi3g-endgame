/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

void bt_devNotifyAll(void) __asm__("FUN_081e07d4");

void bt_devNotifyAll(void)
{
    bt_devNotify(0);
}
