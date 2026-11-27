/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_lnkSetPktType(struct bt_lnk *l, unsigned short type) __asm__("FUN_081f0068");

int bt_lnkSetPktType(struct bt_lnk *l, unsigned short type)
{
    int ret = 0;

    if (l == 0)
        return 18;
    if (!(type & 0xc418))
        return 18;
    if (l->s30.busy) {
        if (&l->s30 == bt_glob.cur)
            ret = 19;
        else
            l->pktType = type;
    } else {
        l->s30.busy = 42;
        l->pktType = type;
        dl_insertTail(&bt_glob.hq[1], &l->s30.dl);
    }
    return ret;
}
