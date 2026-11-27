/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chValid(struct bt_ch *c) __asm__("FUN_081f6cce");
int bt_chOpenTest(struct bt_ch *c) __asm__("FUN_081f6cfc");
int bt_chSendMsc(struct bt_ch *c, void *arg, int x) __asm__("FUN_081f45f8");

int bt_chFlowSet(struct bt_ch *c, void *arg, int later) __asm__("FUN_081f40ac");

int bt_chFlowSet(struct bt_ch *c, void *arg, int later)
{
    struct bt_dlc *d;
    int ret = 1;

    if (!bt_chValid(c))
        return 18;
    d = &bt_glob.dlc[c->f51][c->f52];
    if (bt_chOpenTest(c) && (d->flags & 4)) {
        if (!later) {
            ret = bt_chSendMsc(c, arg, 0);
            if (ret == 2) {
                bt_glob.dlc[c->f51][c->f52].flags &= ~4;
                ret = 0;
            } else if (ret == 12)
                c->f54 |= 32;
        } else {
            c->f54 |= 16;
            ret = 0;
        }
    }
    return ret;
}
