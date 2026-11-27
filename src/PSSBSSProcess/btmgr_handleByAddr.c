/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"
#include "btlink.h"

int bt_lnkHandle(struct btmgr_dev *l) __asm__("FUN_081f1208");

int btmgr_handleByAddr(const char *addr) __asm__("FUN_08202968");

int btmgr_handleByAddr(const char *addr)
{
    struct bt_addr a;
    int owner;
    int *state;
    struct btmgr_dev *dev;

    a = bt_str2addr(addr);
    dev = btmgr_devFind(a.b, &owner, &state);
    if (dev != 0)
        return bt_lnkHandle(dev);
    return 0;
}
