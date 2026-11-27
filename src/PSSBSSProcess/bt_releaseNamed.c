/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

int bt_releaseNamed(const char *name) __asm__("FUN_081d5e48");

int bt_releaseNamed(const char *name)
{
    struct bt_named *e = bt_findNamed(name);

    if (e)
        e->used = 0;
    return e == 0;
}
