/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_lnkRegDrop(struct dl *r, struct bt_lnk *l) __asm__("FUN_081f077c");

int bt_lnkRegDrop(struct dl *r, struct bt_lnk *l)
{
    if (dl_contains(&bt_glob.hq[1], &l->dl) && l->busy == 5) {
        dl_unlink(&l->dl);
        dl_unlink(r);
        return 0;
    }
    if (l->used != 1)
        return 1;
    dl_unlink(r);
    if (l->regs.next != &l->regs)
        return 0;
    l->s18.busy = 37;
    dl_insertHead(&bt_glob.hq[1], &l->s18.dl);
    bt_hciKick();
    return 0;
}
