/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_scoReject(struct bt_sco *s, struct bt_reg *r, unsigned char reason) __asm__("FUN_081f28a4");

int bt_scoReject(struct bt_sco *s, struct bt_reg *r, unsigned char reason)
{
    if (s == 0 || ((struct bt_reg *)s->lnk->reg)->cb != r->cb)
        return 18;
    s->f28 = reason;
    s->busy = 29;
    dl_insertTail(&bt_glob.hq[1], &s->dl);
    bt_hciKick();
    return 2;
}
