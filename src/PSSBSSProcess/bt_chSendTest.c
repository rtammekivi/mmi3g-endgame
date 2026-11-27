/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chValid(struct bt_ch *c) __asm__("FUN_081f6cce");
int bt_chOpenTest(struct bt_ch *c) __asm__("FUN_081f6cfc");
int bt_chSendData(struct bt_ch *c, unsigned char n, int type) __asm__("FUN_081f4768");

int bt_chSendTest(struct bt_ch *c, unsigned char n) __asm__("FUN_081f401c");

int bt_chSendTest(struct bt_ch *c, unsigned char n)
{
    struct bt_dlc *d;
    int ret = 1;

    if (!bt_chValid(c))
        return 18;
    d = &bt_glob.dlc[c->f51][c->f52];
    if (bt_chOpenTest(c) && c->st == 1) {
        ret = 19;
        if (!(d->flags & 2))
            ret = bt_chSendData(c, n, 2);
    }
    return ret;
}
