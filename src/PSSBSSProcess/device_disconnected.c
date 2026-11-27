/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

int device_disconnected(const char *addr) __asm__("FUN_081e0b4c");

int device_disconnected(const char *addr)
{
    int ret = 0;
    unsigned i;

    if (addr == 0)
        return 3;
    i = bt_devFind(addr);
    if (i == 40)
        ret = 5;
    else {
        bt_devs[i].conns--;
        bt_devNotify((void *)i);
    }
    return ret;
}
