/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int btlink_addrcmp(const void *a, int alen, const void *b, int blen) __asm__("FUN_081d5c4c");

struct bt_ldev *bt_ldevFind(unsigned char *addr) __asm__("FUN_081ef764");

struct bt_ldev *bt_ldevFind(unsigned char *addr)
{
    struct bt_ldev *d;

    if (addr)
        for (d = (struct bt_ldev *)bt_ldevs.next; d != (struct bt_ldev *)&bt_ldevs;
             d = (struct bt_ldev *)d->dl.next)
            if (btlink_addrcmp(d->addr, 6, addr, 6) == 1)
                goto out;
    d = 0;
out:
    return d;
}
