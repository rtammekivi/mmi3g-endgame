/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"
#include "btlink.h"

int bt_getLocalAddr(struct bt_addr *addr) __asm__("FUN_081f04d4");
char *bt_addr2str(const void *addr, char *buf) __asm__("FUN_081e98cc");

int btmgr_readLocalAddr(char *buf) __asm__("FUN_08202658");

int btmgr_readLocalAddr(char *buf)
{
    int ret = 0;
    struct bt_addr a;

    if (btmgr.busy != 0)
        return 2;
    if (buf == 0)
        return 3;
    if (bt_getLocalAddr(&a) != 0)
        ret = 5;
    else
        bt_addr2str(&a, buf);
    return ret;
}
