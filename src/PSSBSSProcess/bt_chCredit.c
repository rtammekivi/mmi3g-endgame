/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btch.h"

int bt_chValid(struct bt_ch *c) __asm__("FUN_081f6cce");
int bt_chOpenTest(struct bt_ch *c) __asm__("FUN_081f6cfc");
void bt_chCreditSend(struct bt_ch *c) __asm__("FUN_081f74bc");

int bt_chCredit(struct bt_ch *c, unsigned char n) __asm__("FUN_081f4234");

int bt_chCredit(struct bt_ch *c, unsigned char n)
{
    int ret = 0;

    if (!bt_chValid(c))
        return 18;
    if (bt_chOpenTest(c) && c->st == 1) {
        if (c->f7a + n + c->f7e <= 255) {
            c->f7a += n;
            bt_chCreditSend(c);
        } else
            ret = 1;
    } else
        ret = 17;
    return ret;
}
