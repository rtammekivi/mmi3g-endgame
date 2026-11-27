/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "btstack.h"

void bt_l2chFlushTx(struct bt_l2ch *c) __asm__("FUN_08229940");
void bt_l2chDeliver(struct bt_l2ch *c, unsigned char ev, unsigned short n) __asm__("FUN_082297c8");
void bt_l2chFree(struct bt_l2ch *c) __asm__("FUN_08229814");
void bt_l2chClose(struct bt_l2ch *c, unsigned short reason) __asm__("FUN_082299a4");
int bt_l2optLen(unsigned char *opt, unsigned short len, unsigned short *out) __asm__("FUN_08229a18");

void bt_l2chClose(struct bt_l2ch *c, unsigned short reason)
{
    c->st = 1;
    bt_l2chFlushTx(c);
    if (c->cnt != 0) {
        c->result = reason;
        return;
    }
    c->st = 0;
    if ((c->flags >> 10 ^ 1) & 1)
        bt_l2chDeliver(c, 4, reason);
    bt_l2chFree(c);
}

int bt_l2optLen(unsigned char *opt, unsigned short len, unsigned short *out)
{
    *out = 0;
    while (len) {
        *out += opt[1] + 2;
        len = len - opt[1] - 2;
        opt += opt[1] + 2;
        if ((short)len < 0)
            return 0;
    }
    return 1;
}

