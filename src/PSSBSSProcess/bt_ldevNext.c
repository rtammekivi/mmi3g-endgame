/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_ldevNext(struct bt_ldev **it) __asm__("FUN_081ef708");

int bt_ldevNext(struct bt_ldev **it)
{
    int ret = 0;

    if (it == 0)
        ret = 18;
    else {
        if (*it) {
            if (!dl_contains(&bt_ldevs, &(*it)->dl)) {
                ret = 1;
                goto out;
            }
            *it = (struct bt_ldev *)(*it)->dl.next;
        } else
            *it = (struct bt_ldev *)bt_ldevs.next;
        if (*(struct dl **)it == &bt_ldevs) {
            *it = 0;
            ret = 13;
        }
    }
out:
    return ret;
}
