/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

void bt_lnkGetAddr(struct bt_lnk *l, unsigned char *addr) __asm__("FUN_081f121c");

void bt_lnkGetAddr(struct bt_lnk *l, unsigned char *addr)
{
    memcpy(addr, l->addr, 6);
}
