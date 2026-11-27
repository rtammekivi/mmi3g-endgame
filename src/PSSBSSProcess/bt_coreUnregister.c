/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

int bt_coreUnregister(struct dl *r) __asm__("FUN_081ea674");

int bt_coreUnregister(struct dl *r)
{
    if (r == 0)
        return 18;
    if (dl_contains(&bt_coreRegs, r) == 0)
        return 18;
    dl_unlink(r);
    return 0;
}
