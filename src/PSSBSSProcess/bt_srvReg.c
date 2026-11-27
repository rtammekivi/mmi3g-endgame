/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btch.h"

int bt_srvAdd(struct bt_ch *c, unsigned char *srv) __asm__("FUN_081f6fa8");

int bt_srvReg(struct bt_ch *c, unsigned char *srv) __asm__("FUN_081f38f4");

int bt_srvReg(struct bt_ch *c, unsigned char *srv)
{
    if (c == 0)
        return 18;
    if (c->f8 == 0)
        return 18;
    if (srv == 0)
        return 18;
    if ((unsigned char)(*srv - 1) > 7)
        return 18;
    return bt_srvAdd(c, srv);
}
