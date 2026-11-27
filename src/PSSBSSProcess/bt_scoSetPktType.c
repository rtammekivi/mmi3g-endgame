/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_scoSetPktType(struct bt_sco *s, unsigned short pktType) __asm__("FUN_081f278c");

int bt_scoSetPktType(struct bt_sco *s, unsigned short pktType)
{
    if (s == 0)
        return 18;
    if ((pktType & 0xe0) == 0)
        return 18;
    if (s->st != 3)
        return 17;
    if (s->busy)
        return 11;
    s->f26 = pktType;
    s->busy = 43;
    dl_insertTail(&bt_glob.hq[1], &s->dl);
    bt_hciKick();
    return 2;
}
