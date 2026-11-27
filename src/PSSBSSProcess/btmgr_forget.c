/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"
#include "btlink.h"

int bt_histForget(struct bt_addr *addr) __asm__("FUN_081f0d44");

int btmgr_forget(const char *addr) __asm__("FUN_08202824");

int btmgr_forget(const char *addr)
{
    int ret = 0;
    struct bt_addr a;

    if (btmgr.busy != 0)
        return 2;
    if (addr == 0)
        return 3;
    a = bt_str2addr(addr);
    if (bt_histForget(&a) != 0)
        ret = 5;
    return ret;
}
