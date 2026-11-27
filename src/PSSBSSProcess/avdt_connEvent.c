/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

void avdt_chOpen(void *ch, unsigned short cid, void (*rx)(void), int tmo) __asm__("FUN_08222afc");
void avdt_chClose(void *ch) __asm__("FUN_08222b44");
void avdt_chFlush(void *ch) __asm__("FUN_08222ff0");
void avdt_chRecv(void *ch, void *p, unsigned short n, int a) __asm__("FUN_08222b74");
void avdt_rxEvent(void) __asm__("FUN_0821e1a8");
int avdt_lnkClose(struct avdt_lnk *l) __asm__("FUN_0821d0ac");
int avdt_lnkAccept(struct avdt_lnk *l, int ok) __asm__("FUN_0821d124");
void avdt_sepInsert(struct avdt_sep *s) __asm__("FUN_0821d174");
void avdt_sepReset(struct avdt_sep *s, unsigned char err, void *p, unsigned short len, void *data) __asm__("FUN_0821deb4");

void avdt_connClosed(struct avdt_conn *c, void *p, void *data) __asm__("FUN_0821f1a4");
void avdt_connEvent(struct avdt_lnk *l, struct avdt_lev *e) __asm__("FUN_0821f1f0");
void avdt_sepEvent(struct avdt_lnk *l, struct avdt_lev *e) __asm__("FUN_0821f34c");

void avdt_connEvent(struct avdt_lnk *l, struct avdt_lev *e)
{
    struct avdt_conn *c = (struct avdt_conn *)((char *)l - 8);
    struct avdt_cev ev;
    struct dl *n, *next;

    ev.data = (void *)e->f4;
    switch (e->type) {
    case 1:
        avdt_chOpen(c->ch, c->lnk.cid, avdt_rxEvent, 3000);
        c->label = 0;
        ev.type = 1;
        ev.f14 = 0;
        ev.len = 0xf0;
        ev.c = c;
        ev.p = e->fc;
        c->cb(c, &ev);
        break;
    case 2:
        ev.type = 2;
        ev.f14 = 0;
        ev.len = 0xf0;
        ev.c = c;
        ev.p = e->fc;
        c->cb(c, &ev);
        break;
    case 3:
        avdt_chClose(c->ch);
        if (c->q.next == &c->q)
            goto closed;
        n = c->q.next;
        do {
            next = n->next;
            if (avdt_lnkBusy(&((struct avdt_sep *)n)->lnk) == 0) {
                dl_unlink(n);
                avdt_sepInsert((struct avdt_sep *)n);
                avdt_sepReset((struct avdt_sep *)n, ((struct avdt_sep *)n)->f80, 0, 0, (void *)e->f4);
            }
            n = next;
        } while (n != &c->q);
        if (c->q.next != n)
            avdt_lnkClose(&((struct avdt_sep *)c->q.next)->lnk);
        else
closed:
            avdt_connClosed(c, e->fc, (void *)e->f4);
        break;
    case 4:
        avdt_chFlush(c->ch);
        break;
    case 5:
        avdt_chRecv(c->ch, e->fc, e->f8, 1);
        break;
    }
}

void avdt_sepEvent(struct avdt_lnk *l, struct avdt_lev *e)
{
    struct avdt_sep *s = (struct avdt_sep *)((char *)l - 16);
    struct avdt_conn *c = s->conn;
    struct avdt_cev ev;

    ev.data = (void *)e->f4;
    switch (e->type) {
    case 1:
        ev.type = 11;
        ev.f14 = 0;
        ev.sep = s;
        ev.c = c;
        ev.p = &s->d3;
        ev.len = 24;
        c->cb(c, &ev);
        break;
    case 2:
        avdt_lnkAccept(l, 1);
        break;
    case 3:
        dl_unlink(&s->link);
        avdt_sepInsert(s);
        avdt_sepReset(s, s->f80, 0, 0, (void *)e->f4);
        if (avdt_lnkBusy(&c->lnk) == 0) {
            if (c->q.next != &c->q)
                avdt_lnkClose(&((struct avdt_sep *)c->q.next)->lnk);
            else
                avdt_connClosed(c, e->fc, (void *)e->f4);
        }
        break;
    case 4:
        ev.type = 23;
        ev.c = c;
        ev.f14 = 0;
        ev.sep = s;
        ev.p = e->fc;
        ev.len = 0;
        c->cb(c, &ev);
        break;
    case 5:
        ev.type = 22;
        ev.c = c;
        ev.f14 = 0;
        ev.sep = s;
        ev.p = e->fc;
        ev.len = e->f8;
        c->cb(c, &ev);
        break;
    }
}
