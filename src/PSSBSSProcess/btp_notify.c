/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int btp_devBusy(void *sub) __asm__("FUN_0821ca34");
int btp_devDisconnect(void *sub) __asm__("FUN_0821c0f8");
int btp_devClose(void *sub) __asm__("FUN_0821bfd8");
int btp_devStart(void *sub, void (*cb)()) __asm__("FUN_0821bf54");
void btp_devEvent() __asm__("FUN_08214dec");
void btp_flush(struct btp_conn *c) __asm__("FUN_08214ae8");
int bt_linkStop(void *l) __asm__("FUN_081e7d80");
int bt_linkFree(void *l) __asm__("FUN_081e7bb8");
int btp_subSetMode(void *d, unsigned char m) __asm__("FUN_0821c38c");

void btp_notify(struct btp_conn *c, struct btp_ev *e) __asm__("FUN_08214b3c");
void btp_devDone(struct btp_dev *d) __asm__("FUN_08214c5c");
int btp_sendNext(struct btp_conn *c) __asm__("FUN_08214d54");

void btp_notify(struct btp_conn *c, struct btp_ev *e)
{
    struct btp_msg m;

    if (c->flags & 64) {
        m.type = 8;
        m.f2 = 0;
        m.f8 = 0;
        m.f4 = 0;
    } else {
        if (c->dev->open == 1 && btp_devBusy(c->dev->sub) != 0 && (c->flags & 4)
                && (!(c->flags & 2) || c->sub.f1c == 0 || *(unsigned char *)c->sub.f1c == 0)) {
            bt_memcpy(&c->ev, e, 28);
            if (e->fc != 0) {
                c->ev.f18 = (struct btp_dev *)c->evData;
                bt_memcpy(c->evData, e->f18, 20);
            }
            if (btp_devDisconnect(c->dev->sub) == 2)
                return;
        }
        c->dev->open = 0;
        if (c->peer != 0) {
            dl_insertTail(&btpool_bufFree, &c->peer->link);
            c->peer = 0;
        }
        btp_flush(c);
        c->dev = 0;
        c->flags = 0;
        m.type = 7;
        m.fc = e->f18;
        m.f2 = e->fc;
        m.f8 = e->f14;
        m.f4 = e->f10;
        bt_memset(&c->ev, 0, 28);
    }
    c->cb(c, &m);
}

void btp_devDone(struct btp_dev *d)
{
    struct dl *l, *n;

    if (dl_contains(&btpool.used, &d->link) != 0) {
        d->f1f2 = 0;
        dl_unlink(&d->link);
        btp_devClose(d->sub);
        dl_insertTail(&btpool.free, &d->link);
        for (l = btpool_bufs.used.next; l != &btpool_bufs.used; l = n) {
            struct btp_conn *c = (struct btp_conn *)l;

            n = l->next;
            if (c->dev == d) {
                c->flags &= ~64;
                btp_notify(c, &c->ev);
            }
        }
        bt_linkStop(d->f1f4);
        bt_linkFree(d->f1f4);
    }
    if (btpool.cur == 0 && btpool_bufs.used.next != &btpool_bufs.used) {
        btpool.cur = (struct btp_dev *)dl_removeHead(&btpool.free);
        if (btp_devStart(btpool.cur->sub, btp_devEvent) == 1) {
            dl_insertTail(&btpool.free, &btpool.cur->link);
            btpool.cur = 0;
        }
    }
}

int btp_sendNext(struct btp_conn *c)
{
    int ret = 1;

    if (c->peer != 0) {
        dl_insertTail(&btpool_bufFree, &c->peer->link);
        c->peer = 0;
    }
    while (c->rxq.next != &c->rxq) {
        c->peer = (struct btp_peer *)dl_removeHead(&c->rxq);
        ret = btp_subSetMode(c->dev->sub, c->peer->id);
        if (ret == 2)
            break;
        ret = 1;
        dl_insertTail(&btpool_bufFree, &c->peer->link);
        c->peer = 0;
    }
    return ret;
}
