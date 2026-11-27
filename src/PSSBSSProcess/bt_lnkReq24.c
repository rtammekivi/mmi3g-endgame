/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_lnkModeCheck(struct bt_lnk *l, unsigned char op) __asm__("FUN_081ef658");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_lnkReq24(struct bt_lnk *l) __asm__("FUN_081f1008");

int bt_lnkReq24(struct bt_lnk *l)
{
    int ret = bt_lnkModeCheck(l, 24);

    if (ret == 0) {
        l->busy = 24;
        dl_insertTail(&bt_glob.hq[1], &l->dl);
        bt_hciKick();
        ret = 2;
    }
    return ret;
}
