/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

unsigned bt_devIndex(const char *addr) __asm__("FUN_081e0994");

unsigned bt_devIndex(const char *addr)
{
    unsigned ret = bt_devCount;

    if (addr)
        ret = bt_devFind(addr);
    return ret;
}
