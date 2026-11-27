/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

char *bt_devFindInfo(const char *addr) __asm__("FUN_081e0958");

char *bt_devFindInfo(const char *addr)
{
    char *ret = 0;
    unsigned i;

    if (addr == 0)
        return 0;
    i = bt_devFind(addr);
    if (i < 40)
        ret = (char *)&bt_devs[i].cod;
    return ret;
}
