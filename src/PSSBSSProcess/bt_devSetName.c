/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");

int bt_devSetName(const char *addr, const char *name, int flag) __asm__("FUN_081e09b8");

int bt_devSetName(const char *addr, const char *name, int flag)
{
    int ret = 0;
    unsigned i;

    if (addr == 0)
        return 3;
    if (name == 0)
        return 3;
    i = bt_devFind(addr);
    if (i == 40)
        ret = 5;
    else if (flag != 0 || bt_devs[i].f12c == 0) {
        if (StarRec_PAL_strcmp(bt_devs[i].name, name) != 0) {
            StarRec_PAL_strncpy(bt_devs[i].name, name, 0xf9);
            bt_devs[i].name[0xf8] = 0;
            bt_devs[i].f12c = flag;
            bt_devNotify((void *)i);
        }
    }
    return ret;
}
