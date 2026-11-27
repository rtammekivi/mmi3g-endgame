/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

unsigned bt_devFind(const char *addr)
{
    unsigned i;
    unsigned found = 40;

    for (i = 0; i < bt_devCount && found == 40; i++)
        if (StarRec_PAL_strcmp(addr, bt_devs[i].addr) == 0)
            found = i;
    return found;
}
