/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

int bt_devSetInfo(const char *addr, void *info, struct bt_cod cod) __asm__("FUN_081e1c40");

int bt_devSetInfo(const char *addr, void *info, struct bt_cod cod)
{
    int ret = 0;
    unsigned i;

    if (addr == 0)
        return 3;
    i = bt_devFind(addr);
    if (i == 40) {
        if (bt_devAdd(addr, info, bt_emptyName, 1, cod, ret, ret) == 0)
            ret = 5;
    } else {
        bt_devs[i].f14 = info;
        switch (bt_devs[i].state) {
        case 0:
            bt_devs[i].state = 1;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
        default:
            ret = 5;
            break;
        }
        bt_devs[i].cod = cod;
    }
    return ret;
}
