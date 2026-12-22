/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avct.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int avct_l2Send(void *l, struct avct_frame *f) __asm__("FUN_08222ee0");
int avct_txKick(struct avct_chan *c) __asm__("FUN_0821b7d8");
int avct_txKick2(struct avct_chan *c) __asm__("FUN_0821b8c0");

static int avct_txNext(struct avct_chan *c)
{
    struct avct_pkt *p;
    struct avct_frame *f;
    int ret;

    if (c->txq.next == &c->txq)
        return 13;
    p = (struct avct_pkt *)dl_removeHead(&c->txq);
    c->cur = p;
    f = p->rsp ? &c->fr1 : &c->fr0;
    f->f9 = p->rsp ? 2 : 0;
    f->f16 = 0x110e;
    f->f15 = 2;
    f->fa = p->len + 3;
    f->fb = p->f9 & 15;
    f->fc = (p->fa << 3) + p->fb;
    f->fd = p->fc;
    if (p->len != 0)
        bt_memcpy(f->data, p->data, p->len);
    f->f18 = p->f14;
    f->f1c = p->f18;
    f->f8 = p->f8;
    ret = avct_l2Send(c->l2, f);
    if (ret == 2)
        c->busy = 1;
    return ret;
}

int avct_txKick(struct avct_chan *c)
{
    return avct_txNext(c);
}

int avct_txKick2(struct avct_chan *c)
{
    return avct_txNext(c);
}
