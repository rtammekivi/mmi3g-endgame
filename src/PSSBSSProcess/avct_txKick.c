/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avct.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int avct_l2Send(void *l, struct avct_frame *f) __asm__("FUN_08222ee0");
int avct_txKick(struct avct_chan *c) __asm__("FUN_0821b7d8");
int avct_txKick2(struct avct_chan *c) __asm__("FUN_0821b8c0");

int avct_txKick(struct avct_chan *c)
{
    struct avct_pkt *p;
    int ret = 13;

    if (c->txq.next != &c->txq) {
    p = (struct avct_pkt *)dl_removeHead(&c->txq);
    c->cur = p;
    c->fr0.f9 = 0;
    c->fr0.f16 = 0x110e;
    c->fr0.f15 = 2;
    c->fr0.fa = p->len + 3;
    c->fr0.fb = p->f9 & 15;
    c->fr0.fc = p->fa << 3;
    c->fr0.fc += p->fb;
    c->fr0.fd = p->fc;
    if (p->len != 0)
        bt_memcpy(c->fr0.data, p->data, p->len);
    c->fr0.f18 = p->f14;
    c->fr0.f1c = p->f18;
    c->fr0.f8 = p->f8;
    ret = avct_l2Send(c->l2, &c->fr0);
    if (ret == 2)
        c->busy = 1;
    }
    return ret;
}

int avct_txKick2(struct avct_chan *c)
{
    struct avct_pkt *p;
    int ret = 13;

    if (c->txq.next != &c->txq) {
    p = (struct avct_pkt *)dl_removeHead(&c->txq);
    c->cur = p;
    c->fr1.f9 = 2;
    c->fr1.f16 = 0x110e;
    c->fr1.f15 = 2;
    c->fr1.fa = p->len + 3;
    c->fr1.fb = p->f9 & 15;
    c->fr1.fc = p->fa << 3;
    c->fr1.fc += p->fb;
    c->fr1.fd = p->fc;
    if (p->len != 0)
        bt_memcpy(c->fr1.data, p->data, p->len);
    c->fr1.f18 = p->f14;
    c->fr1.f1c = p->f18;
    c->fr1.f8 = p->f8;
    ret = avct_l2Send(c->l2, &c->fr1);
    if (ret == 2)
        c->busy = 1;
    }
    return ret;
}
