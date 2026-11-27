/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_l2discReq(struct bt_l2ch *c) __asm__("FUN_08227e80");
struct bt_l2ch *bt_l2chValid(unsigned short cid) __asm__("FUN_08229570");
int bt_l2disconnect(unsigned short cid) __asm__("FUN_08227f88");

int bt_l2disconnect(unsigned short cid)
{
    struct bt_l2ch *c;
    unsigned char st;
    unsigned short one;

    c = bt_l2chValid(cid);
    if (c != 0) {
        st = c->st;
        one = 1;
        if (st <= one)
            return 1;
        if (st == 3 && ((c->flags >> 9 ^ 1) & 1))
            return 1;
        if (c->rcid != 0)
            goto disc;
    }
    return 1;
disc:
    if (st > 5)
        return 19;
    bt_glob.ev.n = one;
    bt_l2discReq(c);
}
