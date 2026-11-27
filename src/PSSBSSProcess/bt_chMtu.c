/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chValid(struct bt_ch *c) __asm__("FUN_081f6cce");
int bt_chOpenTest(struct bt_ch *c) __asm__("FUN_081f6cfc");

unsigned short bt_chMtu(struct bt_ch *c) __asm__("FUN_081f418c");

unsigned short bt_chMtu(struct bt_ch *c)
{
    unsigned short ret = 0;

    if (!bt_chValid(c))
        return 0;
    if (bt_chOpenTest(c) && c->st == 1) {
        if (bt_glob.mux[c->f51].flags & 0x80)
            ret = bt_glob.dlc[c->f51][c->f52].ch->mtu - 1;
        else
            ret = bt_glob.dlc[c->f51][c->f52].ch->mtu;
    }
    return ret;
}
