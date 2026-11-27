/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_regRemove2(struct dl *r) __asm__("FUN_081f0aac");

int bt_regRemove2(struct dl *r)
{
    if (r && dl_contains(&bt_glob.hq[2], r)) {
        dl_unlink(r);
        return 0;
    }
    return 1;
}
