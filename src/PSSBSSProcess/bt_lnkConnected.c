/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");
void bt_lnkFree(struct bt_lnk *l) __asm__("FUN_081ee104");

void bt_lnkConnected(struct bt_lnk *l) __asm__("FUN_081eeb18");

void bt_lnkConnected(struct bt_lnk *l)
{
    if (dl_contains(&bt_glob.hq[1], &l->dl)) {
        if (l->busy >= 19 && l->busy <= 24) {
            l->busy = 0;
            dl_unlink(&l->dl);
        } else {
            if (l->busy == 5) {
                dl_unlink(&l->dl);
                bt_glob.f2018[0]--;
                bt_lnkFree(l);
            }
            return;
        }
    }
    if (l->used == 3) {
        l->used = 4;
        l->f88 = 0;
        if (l->busy == 0) {
            l->busy = 8;
            dl_insertTail(&bt_glob.hq[1], &l->dl);
            bt_hciKick();
        }
    }
}
