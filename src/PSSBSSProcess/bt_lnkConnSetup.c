/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int FUN_081f0068(struct bt_lnk *l, unsigned short v);
void bt_scanQueue(unsigned char which) __asm__("FUN_081eda2c");
void bt_hciKick(void) __asm__("FUN_081ebc34");
void FUN_081f34b0(void *a);
void bt_lnkConnDone(struct bt_lnk *l, unsigned char ev) __asm__("FUN_081eec28");

void bt_lnkConnSetup(struct bt_lnk *l) __asm__("FUN_081ef444");

void bt_lnkConnSetup(struct bt_lnk *l)
{
    unsigned char ev;

    if (l->busy == 5) {
        ev = 7;
        l->maxIntv = bt_glob.f20f0;
    } else {
        ev = 4;
        l->maxIntv = bt_glob.f20ee;
    }
    if (bt_glob.f31 == 0 && l->busy != 7) {
        FUN_081f0068(l, l->pktType);
        if (bt_glob.f2018[1] == 0)
            bt_scanQueue(1);
        l->s0c.busy = 33;
        dl_insertHead(&bt_glob.hq[1], &l->s0c.dl);
        if (l->busy == 6) {
            l->s24.busy = 40;
            dl_insertHead(&bt_glob.hq[1], &l->s24.dl);
            l->role = l->role == 1 ? 4 : 5;
        }
        bt_hciKick();
    } else if (dl_contains(&bt_glob.hq[1], &l->dl) == 1)
        dl_unlink(&l->dl);
    if (l->f79 >= 4 && l->f79 <= 5)
        FUN_081f34b0(l);
    bt_lnkConnDone(l, ev);
}
