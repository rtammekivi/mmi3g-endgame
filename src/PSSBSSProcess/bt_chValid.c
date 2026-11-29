/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chValid(struct bt_ch *c) __asm__("FUN_081f6cce");

int bt_chValid(struct bt_ch *c)
{
    int ret = 0;

    if (c != 0 && c->f52 < 16) {
        int ok;

        if (c->f51 > 6)
            ok = 0;
        else
            ok = 1;
        ret = ok;
    }
    return ret;
}
