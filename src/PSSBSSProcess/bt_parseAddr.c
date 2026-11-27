/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

int bt_parseAddr(const char *s, struct bt_addr *addr) __asm__("FUN_082022e4");
int bt_addrFormat(struct bt_addr addr, char *buf) __asm__("FUN_0820230c");
char *bt_addr2str(const void *addr, char *buf) __asm__("FUN_081e98cc");

int bt_parseAddr(const char *s, struct bt_addr *addr)
{
    if (s == 0)
        return 3;
    if (addr == 0)
        return 3;
    *addr = bt_str2addr(s);
    return 0;
}

int bt_addrFormat(struct bt_addr addr, char *buf)
{
    if (buf == 0)
        return 3;
    bt_addr2str(&addr, buf);
    return 0;
}
