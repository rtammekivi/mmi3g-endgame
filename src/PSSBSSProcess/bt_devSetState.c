/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

int bt_devSetState(const char *addr, void *info, unsigned state) __asm__("FUN_081e0a78");

int bt_devSetState(const char *addr, void *info, unsigned state)
{
    int ret = 0;
    unsigned i;

    if (addr == 0)
        return 3;
    i = bt_devFind(addr);
    if (i == 40)
        ret = 5;
    else {
        if (info)
            bt_devs[i].f14 = info;
        bt_devs[i].state = state;
        if (state <= 1) {
            bt_devs[i].conns = 0;
            bt_devs[i].f124 = 0;
        }
        bt_devNotify((void *)i);
    }
    return ret;
}
