/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btch.h"

int bt_chValid(struct bt_ch *c) __asm__("FUN_081f6cce");
int bt_chOpenTest(struct bt_ch *c) __asm__("FUN_081f6cfc");
int bt_chSendFrame(unsigned char type, unsigned char a, unsigned char b) __asm__("FUN_081f57e0");

int bt_chSendCtl(struct bt_ch *c, int on) __asm__("FUN_081f3e80");

int bt_chSendCtl(struct bt_ch *c, int on)
{
    int ret;

    if (!bt_chValid(c))
        return 18;
    if (!bt_chOpenTest(c))
        return 1;
    if (c->st != 3)
        return 1;
    if (on)
        ret = bt_chSendFrame(0x73, c->f51, c->f53);
    else
        ret = bt_chSendFrame(0x1f, c->f51, c->f53);
    return ret;
}
