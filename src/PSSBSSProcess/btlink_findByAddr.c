/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

struct btlink_entry *btlink_findByAddr(const void *addr)
{
    struct btlink_entry *e = btlink_entries;
    int i;

    for (i = 0; i < 2; i++, e++)
        if (e->used == 1 && btlink_addrcmp(e->addr, 6, addr, 6) == 1)
            break;
    if (i == 2)
        e = 0;
    return e;
}
