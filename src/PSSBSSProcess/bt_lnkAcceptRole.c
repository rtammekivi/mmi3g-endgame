/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_lnkAcceptRole(struct bt_lnk *l, unsigned char role) __asm__("FUN_081f0840");

int bt_lnkAcceptRole(struct bt_lnk *l, unsigned char role)
{
    if (l == 0 || role > 1)
        return 18;
    if (bt_glob.hciState > 1)
        return 22;
    if (l->used != 2 || l->busy)
        return 1;
    l->busy = 6;
    l->f73 = 0;
    l->acceptRole = role;
    l->role = role;
    dl_insertTail(&bt_glob.hq[1], &l->dl);
    bt_hciKick();
    return 2;
}
