/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"
#include "avdt.h"

struct btp_cap {
    struct dl link;
    unsigned short id;
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int obex_linkAdd(void *l, void (*cb)(void *l, unsigned char ev, int arg)) __asm__("FUN_081e7adc");
int obex_linkOpen(void *l, const unsigned char *addr) __asm__("FUN_081e7c08");
void btp_linkEvent(void *l, unsigned char ev, int err) __asm__("FUN_08215370");
int avdt_accept(struct avdt_conn *c, int ok) __asm__("FUN_0821c098");
int bt_linkStop(void *l) __asm__("FUN_081e7d80");
int bt_linkFree(void *l) __asm__("FUN_081e7bb8");
int obex_linkWake(void *l) __asm__("FUN_081e8108");
int obex_linkStopTimer(void *l) __asm__("FUN_081e7b60");
int btp_devConnect(void *sub) __asm__("FUN_0821c338");
int btp_devStart(void *sub, void (*cb)()) __asm__("FUN_0821bf54");
void btp_devDone(struct btp_dev *d) __asm__("FUN_08214c5c");
int btp_sendNext(struct btp_conn *c) __asm__("FUN_08214d54");
void btp_notify(struct btp_conn *c, void *e) __asm__("FUN_08214b3c");
int btp_subState(struct btp_sub *s) __asm__("FUN_0821ca70");
int btp_subRelease(struct btp_sub *s) __asm__("FUN_0821c658");
void btp_flush(struct btp_conn *c) __asm__("FUN_08214ae8");
unsigned short bt_linkMtu(unsigned short h) __asm__("FUN_082279c0");
int btp_txStart(struct btp_conn *c, struct btp_pkt *p) __asm__("FUN_08214490");

void btp_devEvent(struct avdt_conn *ac, struct avdt_cev *e) __asm__("FUN_08214dec");

static __inline__ void btp_txDone(struct btp_conn *c, struct avdt_cev *e, struct btp_msg *m)
{
    ((unsigned char *)e->p)[14] = 0;
    m->type = 19;
    m->fc = dl_removeHead(&c->txq);
    m->f2 = e->len;
    c->cb(c, m);
}

void btp_devEvent(struct avdt_conn *ac, struct avdt_cev *e)
{
    struct btp_dev *d = (struct btp_dev *)((char *)ac - 8);
    struct btp_conn *c = (struct btp_conn *)((char *)e->sep - 20);
    struct btp_msg m;
    int notify = 0;
    unsigned char *p;
    struct btp_peer *b;
    struct dl *x;
    struct btp_pkt *k;
    unsigned short mtu, len;
    int ret;

    m.f4 = (int)e->data;
    m.f8 = e->f14;
    switch (e->type) {
    case 2:
        if (obex_linkAdd(d->f1f4, btp_linkEvent) != 0)
            break;
        if (obex_linkOpen(d->f1f4, (unsigned char *)e->p + 60) == 0) {
            if (avdt_accept(ac, 1) == 2)
                break;
            bt_linkStop(d->f1f4);
        }
        bt_linkFree(d->f1f4);
        break;
    case 1:
        if (d->pending != 0 && (d->f1f2 & 1) != 0) {
            if (btp_devConnect(d->sub) == 2) {
                d->pending->flags |= 2;
                break;
            }
            btp_devDone(d);
            break;
        }
        if (btpool.free.next != &btpool.free) {
            btpool.cur = (struct btp_dev *)dl_removeHead(&btpool.free);
            if (btp_devStart(btpool.cur->sub, btp_devEvent) == 1) {
                dl_insertTail(&btpool.free, &btpool.cur->link);
                btpool.cur = d;
            }
        } else
            btpool.cur = 0;
        dl_insertTail(&btpool_used, &d->link);
        break;
    case 3:
        btp_devDone(d);
        break;
    case 4:
        if (d->pending == 0 || d->pending->dev != d)
            break;
        p = e->p;
        if (*(int *)(p + 4) != 0)
            break;
        if (p[8] != 0)
            break;
        if (p[9] == d->pending->role)
            break;
        b = (struct btp_peer *)dl_removeHead(&btpool_bufFree);
        if (b == 0)
            break;
        bt_memcpy(&b->id, e->p, 12);
        dl_insertTail(&d->pending->rxq, &b->link);
        break;
    case 5:
        if (d->pending == 0 || d->pending->dev != d)
            break;
        if (e->f14 == 0 && btp_sendNext(d->pending) == 2)
            break;
        d->pending->flags |= 4;
        btp_notify(d->pending, e);
        break;
    case 6:
        if (d->pending == 0 || d->pending->dev != d)
            break;
        c = d->pending;
        if (*(unsigned char *)e->p == 7) {
            c->flags &= ~8;
            if (d->pending->sub.f1c == 0)
                break;
            if (((unsigned char *)e->p)[4] != *(unsigned char *)d->pending->sub.f1c)
                break;
            c->flags |= 8;
            m.type = 3;
            m.f2 = 8;
            m.fc = (unsigned char *)e->p + 4;
            c->cb(c, &m);
        } else if (*(unsigned char *)e->p == 4) {
            c->flags &= ~16;
            for (x = ((struct avdt_sep *)&c->sub)->caps.next; x != 0 && x != &((struct avdt_sep *)&c->sub)->caps; x = x->next) {
                if (*(unsigned short *)((unsigned char *)e->p + 12) == ((struct btp_cap *)x)->id) {
                    c->flags |= 16;
                    m.type = 4;
                    m.f2 = 16;
                    m.fc = (unsigned char *)e->p + 4;
                    c->cb(c, &m);
                    break;
                }
            }
        }
        break;
    case 7:
        if (d->pending == 0 || d->pending->dev != d)
            break;
        c = d->pending;
        if ((c->flags & 32) == 0) {
            if (e->f14 == 0) {
                if (c->flags & 8) {
                    c->flags &= ~2;
                    m.type = 5;
                    m.f2 = 0;
                    c->cb(c, &m);
                } else {
                    if (btp_sendNext(c) == 2)
                        break;
                    c->flags |= 4;
                    btp_notify(c, e);
                }
            } else {
                c->flags |= 4;
                if (btp_subState(&c->sub) != 0)
                    btp_subRelease(&c->sub);
                else
                    btp_notify(c, e);
            }
        } else {
            c->flags &= ~32;
            m.type = 6;
            c->cb(c, &m);
        }
        break;
    case 10:
        if (c->peer != 0) {
            dl_insertTail(&btpool_bufFree, &c->peer->link);
            c->peer = 0;
        }
        c->peer = (struct btp_peer *)dl_removeHead(&btpool_bufFree);
        c->peer->fc = 0;
        c->peer->id = ((struct avdt_sep *)e->sep)->fb;
        c->peer->f10 = ((struct avdt_sep *)e->sep)->f8;
        c->peer->f11 = ((struct avdt_sep *)e->sep)->f9;
        m.type = 1;
        if ((c->flags & 64) == 0)
            d->open++;
        c->dev = d;
        m.fc = e->p;
        notify = 1;
        break;
    case 11:
        m.type = 2;
        btp_flush(c);
        m.fc = e->p;
        notify = 1;
        break;
    case 12:
        c->flags |= 64;
        break;
    case 13:
        c->dev = d;
        if ((int)e->data != 25) {
            btp_notify(c, e);
            c->flags &= ~4;
            break;
        }
        m.type = 7;
        notify = 1;
        break;
    case 14:
        m.type = 9;
        notify = 1;
        break;
    case 15:
        if (m.f4 == 0)
            obex_linkWake(d->f1f4);
        m.type = 10;
        notify = 1;
        break;
    case 16:
        if (m.f4 == 0)
            obex_linkStopTimer(d->f1f4);
        m.type = 11;
        notify = 1;
        break;
    case 17:
        m.type = 12;
        m.fc = e->p;
        notify = 1;
        break;
    case 18:
        m.type = 13;
        m.fc = e->p;
        notify = 1;
        break;
    case 19:
        m.type = 14;
        m.fc = e->p;
        notify = 1;
        break;
    case 20:
        m.type = 15;
        m.fc = e->p;
        notify = 1;
        break;
    case 21:
        if (m.f4 == 0)
            c->flags |= 64;
        m.type = 16;
        notify = 1;
        break;
    case 22:
        m.type = 17;
        m.fc = e->p;
        notify = 1;
        break;
    case 23:
        if (((int *)e->p)[4] == 0) {
            m.type = 18;
            m.fc = e->p;
            notify = 1;
            break;
        }
        k = (struct btp_pkt *)c->txq.next;
        if (k->total > k->f4c) {
            mtu = bt_linkMtu(c->sub.mtu) - 13;
            len = k->len;
            if (len > mtu) {
                k->frags--;
                if ((k->frags & 15) == 0) {
                    k->frags = len / mtu - 64;
                    if (len % mtu != 0)
                        k->frags = len / mtu - 63;
                } else if ((k->frags & 15) > 1)
                    k->frags &= 0x8f;
                else
                    k->frags = 0xa1;
            }
            ret = btp_txStart(c, k);
            if (ret == 2)
                break;
            m.f8 = 0;
            m.f4 = ret;
        }
        btp_txDone(c, e, &m);
        while (c->txq.next != &c->txq) {
            k = (struct btp_pkt *)c->txq.next;
            if (k->f1e == 1)
                break;
            if (btp_txStart(c, k) == 2)
                break;
            btp_txDone(c, e, &m);
        }
        break;
    }
    if (notify != 0 && c->cb != 0) {
        m.f2 = e->len;
        c->cb(c, &m);
    }
}
