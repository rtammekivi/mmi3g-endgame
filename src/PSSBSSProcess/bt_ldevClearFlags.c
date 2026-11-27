/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_ldevNext(struct bt_ldev **it) __asm__("FUN_081ef708");

void bt_ldevClearFlags(void) __asm__("FUN_081efb94");

void bt_ldevClearFlags(void)
{
    struct bt_ldev *d = 0;

    while (bt_ldevNext(&d) == 0)
        if (d->f20 == 0)
            d->flags &= ~1;
}
