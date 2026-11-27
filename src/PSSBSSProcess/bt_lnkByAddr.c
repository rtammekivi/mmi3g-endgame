/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int btlink_addrcmp(const void *a, int alen, const void *b, int blen) __asm__("FUN_081d5c4c");

struct bt_lnk *bt_lnkByAddr(unsigned char *addr) __asm__("FUN_081edfe8");

struct bt_lnk *bt_lnkByAddr(unsigned char *addr)
{
    unsigned int i;

    for (i = 0; i < 7; i++)
        if (bt_glob.lnk[i].used && btlink_addrcmp(bt_glob.lnk[i].addr, 6, addr, 6))
            return &bt_glob.lnk[i];
    return 0;
}
