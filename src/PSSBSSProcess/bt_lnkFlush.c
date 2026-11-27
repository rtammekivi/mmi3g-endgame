/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_l2txDone(struct bt_l2pkt *p, int n, unsigned short handle) __asm__("FUN_082281e4");
void bt_l2chEvent(struct bt_l2ch *c, int ev) __asm__("FUN_08228bd8");
void bt_lnkFlush(struct bt_lnk *l) __asm__("FUN_08228428");

void bt_lnkFlush(struct bt_lnk *l)
{
    unsigned int i;

    while (l->q8c.next != &l->q8c)
        bt_l2txDone((struct bt_l2pkt *)dl_removeHead(&l->q8c), 17, l->handle);
    for (i = 0; i < 0x2b; i++)
        if (bt_glob.l2ch[i].lnk == l)
            bt_l2chEvent(&bt_glob.l2ch[i], 21);
    l->f96 = 0;
    l->f95 = 0;
}

void bt_lnkConnected(struct bt_lnk *l) __asm__("FUN_081eeb18");
int bt_lnkRxReset(struct bt_lnk *l) __asm__("FUN_082284c8");

int bt_lnkRxReset(struct bt_lnk *l)
{
    l->f95 = 5;
    bt_lnkConnected(l);
    return 1;
}
