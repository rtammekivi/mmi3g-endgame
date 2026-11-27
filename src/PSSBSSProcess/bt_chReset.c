/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btch.h"

void bt_chReset(struct bt_ch *c) __asm__("FUN_081f6d44");

void bt_chReset(struct bt_ch *c)
{
    c->mtu = c->f80;
    c->f7a = c->f7f;
    c->f54 = 0;
}
