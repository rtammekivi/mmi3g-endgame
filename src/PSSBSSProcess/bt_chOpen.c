/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btch.h"

int bt_chStart(struct bt_ch *c, void *arg) __asm__("FUN_081f6eb4");

int bt_chOpen(struct bt_ch *c, void *arg, unsigned char n) __asm__("FUN_081f389c");

int bt_chOpen(struct bt_ch *c, void *arg, unsigned char n)
{
    if (c == 0)
        return 18;
    if (c->f8 == 0)
        return 18;
    if (arg == 0)
        return 18;
    if ((unsigned short)(c->mtu - 23) > 644)
        return 18;
    c->f7a = n;
    c->f7f = n;
    c->f54 = 0;
    c->f80 = c->mtu;
    return bt_chStart(c, arg);
}
