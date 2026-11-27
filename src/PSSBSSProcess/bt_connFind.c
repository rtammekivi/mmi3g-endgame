/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

unsigned short bt_connFind(unsigned short h) __asm__("FUN_081eb864");

unsigned short bt_connFind(unsigned short h)
{
    unsigned short i;

    for (i = 0; i < 10; i++) {
        if ((bt_glob.conn[i].flags & 1) && (h & 0xfff) == (bt_glob.conn[i].handle & 0xfff))
            return i;
    }
    return 0xffff;
}
