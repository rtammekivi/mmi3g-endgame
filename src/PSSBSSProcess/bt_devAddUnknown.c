/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

int bt_devAddUnknown(const char *addr) __asm__("FUN_081e1bc8");

int bt_devAddUnknown(const char *addr)
{
    int ret = 0;
    struct bt_cod cod;

    if (addr == 0)
        return 3;
    if (bt_devFind(addr) == 40) {
        cod.major = 1;
        cod.minor = 0;
        cod.service = 0;
        if (bt_devAdd(addr, 0, bt_emptyName, 0, cod, ret, ret) == 0)
            ret = 5;
        else
            bt_devNotify((void *)40);
    }
    return ret;
}
