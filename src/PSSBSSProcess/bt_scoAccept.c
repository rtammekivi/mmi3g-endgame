/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_scoAccept(struct bt_sco *s, struct bt_reg *r) __asm__("FUN_081f2858");

int bt_scoAccept(struct bt_sco *s, struct bt_reg *r)
{
    if (s == 0 || ((struct bt_reg *)s->lnk->reg)->cb != r->cb)
        return 18;
    s->busy = 28;
    dl_insertTail(&bt_glob.hq[1], &s->dl);
    bt_hciKick();
    return 2;
}
