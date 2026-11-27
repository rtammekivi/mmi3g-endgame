/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");
void bt_lnkNotify(struct bt_lnk *l) __asm__("FUN_081ee174");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

void bt_lnkChanged(struct bt_lnk *l) __asm__("FUN_081ee2f4");

void bt_lnkChanged(struct bt_lnk *l)
{
    if (l->used == 4 && l->busy != 8) {
        l->busy = 8;
        dl_insertTail(&bt_glob.hq[1], &l->dl);
        bt_hciKick();
    } else if (l->busy == 24)
        l->busy = 0;
    if (l->used > 2) {
        bt_glob.f30 = 14;
        bt_glob.req = l;
        bt_lnkNotify(l);
        bt_hciNotifyRegs(0x2000);
    }
}
