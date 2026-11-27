/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_coreCmdDone(unsigned short op) __asm__("FUN_081ea7c8");
void bt_hciNotifyLnk(void *l) __asm__("FUN_081ef6b0");
void bt_lnkQueue(struct bt_lnk *l, struct dl *n) __asm__("FUN_08227a14");

int bt_l2txQueue(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short n) __asm__("FUN_08227a80");

void bt_lnkQueue(struct bt_lnk *l, struct dl *n)
{
    dl_insertTail(&l->q8c, n);
    if (l->used != 3)
        return;
    if (l->mode)
        bt_hciNotifyLnk(l);
    if (l->mode != 1 && l->f88 != 0)
        bt_coreCmdDone(l->handle);
}

int bt_l2txQueue(struct bt_l2ch *c, struct bt_l2pkt *p, unsigned short n)
{
    struct bt_lnk *l;
    unsigned int len;

    if (!(p->flags & 4))
        p->hlen = 0;
    len = p->len + p->extra + p->hlen;
    if (n > 2 && len > c->mtu)
        return 1;
    l = c->lnk;
    if (l->used != 3)
        return 17;
    p->cid = c->cid;
    p->n = n;
    c->cnt++;
    bt_lnkQueue(l, &p->dl);
    return 2;
}
