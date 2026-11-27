/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int bt_histForget(void *addr) __asm__("FUN_081f0d44");
int bt_histGet(unsigned int i, void *out) __asm__("FUN_081f0ed4");

int btmgr_forgetAll(void) __asm__("FUN_0820286c");

int btmgr_forgetAll(void)
{
    int ret = 0;
    short i = 0;
    char entry[32];

    if (btmgr.busy != 0)
        return 2;
    while (bt_histGet(i++, entry) == 0) {
        if (bt_histForget(entry) != 0)
            ret = 5;
    }
    return ret;
}
