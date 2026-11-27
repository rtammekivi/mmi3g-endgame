/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avct.h"

struct avct_l2Ev {
    unsigned char type;
    unsigned char f1[3];
    int r;
    unsigned char label;
    unsigned char msg;
    unsigned char pkt;
    unsigned char fb;
    unsigned short pid;
    unsigned char cnt;
    unsigned char ff;
    unsigned short len;
    unsigned char f12[2];
    void *sent;
    unsigned char *p;
};

struct avct_chEv {
    unsigned char code;
    struct avct_chan *c;
    int f8;
    void *p;
};

int avct_smDisconnect(struct avct_sm *s) __asm__("FUN_0821b6f8");
int avct_txKick(struct avct_chan *c) __asm__("FUN_0821b7d8");
int avct_txKick2(struct avct_chan *c) __asm__("FUN_0821b8c0");
int avdt_chSend(void *ch, struct avct_frame *f) __asm__("FUN_08222ee0");

void avct_chEvent(void *l2, struct avct_l2Ev *e) __asm__("FUN_0821b9a8");

#define CB(c, ev) ((void (*)(struct avct_chan *, struct avct_chEv *))(c)->cb)((c), (ev))

static void avct_rxCmd(struct avct_chan *c, struct avct_l2Ev *e)
{
    struct avct_chEv ev;

    if (e->pid != 0x110e) {
        c->fr1.f9 = 3;
        c->fr1.f16 = e->pid;
        c->fr1.f15 = 2;
        c->fr1.f1c = 0;
        c->fr1.f18 = 0;
        c->fr1.fa = 0;
        c->cur = 0;
        c->fr1.f8 = e->label;
        avdt_chSend(c->l2, &c->fr1);
        return;
    }
    c->rx.label = e->label;
    if (e->pkt <= 1) {
        if (e->len <= 2) {
            avct_smDisconnect(&c->sm);
            return;
        }
        c->rx.ctype = e->p[0] & 15;
        c->rx.subunit = e->p[1] >> 3;
        c->rx.id = e->p[1] & 7;
        c->rx.op = e->p[2];
        c->rx.data = e->p + 3;
        c->rx.len = e->len - 3;
        c->rx.last = e->pkt == 1;
        ev.code = 4;
    } else {
        c->rx.len = e->len;
        c->rx.data = e->p;
        c->rx.last = e->pkt == 2;
        ev.code = 9;
    }
    ev.c = c;
    ev.p = &c->rx;
    CB(c, &ev);
}

static void avct_rxRsp(struct avct_chan *c, struct avct_l2Ev *e)
{
    struct avct_chEv ev;

    if (e->pid != 0x110e) {
        avct_smDisconnect(&c->sm);
        return;
    }
    c->rx.label = e->label;
    if (e->pkt <= 1) {
        if (e->len <= 2) {
            avct_smDisconnect(&c->sm);
            return;
        }
        c->rx.ctype = e->p[0] & 15;
        c->rx.subunit = e->p[1] >> 3;
        c->rx.id = e->p[1] & 7;
        c->rx.op = e->p[2];
        c->rx.data = e->p + 3;
        c->rx.len = e->len - 3;
        c->rx.last = e->pkt == 1;
        ev.code = 5;
    } else {
        c->rx.data = e->p;
        c->rx.len = e->len;
        c->rx.last = e->pkt == 2;
        ev.code = 9;
    }
    ev.c = c;
    ev.p = &c->rx;
    CB(c, &ev);
}

static void avct_rxRej(struct avct_chan *c, struct avct_l2Ev *e)
{
    struct avct_chEv ev;

    if (e->pkt <= 1) {
        if (e->len > 2) {
            c->rx.ctype = e->p[0] & 15;
            c->rx.subunit = e->p[1] >> 3;
            c->rx.id = e->p[1] & 7;
            c->rx.op = e->p[2];
            c->rx.len = e->cnt * 671 + 665;
            if (e->pkt == 0)
                c->rx.len++;
            c->rx.data = e->p + 3;
        }
        ev.code = 6;
        ev.c = c;
        ev.p = &c->rx;
        CB(c, &ev);
    } else {
        c->rx.data = e->p;
        c->rx.len = e->len;
    }
    if (c->rx.len != 0) {
        ev.code = 9;
        ev.c = c;
        ev.p = &c->rx;
        CB(c, &ev);
    }
}

void avct_chEvent(void *l2, struct avct_l2Ev *e)
{
    struct avct_chan *c = (struct avct_chan *)((char *)l2 - 28);
    struct avct_chEv ev0;

    switch (e->type) {
    case 0:
        if (c->cur != 0) {
            ev0.f8 = 0;
            ev0.code = 8;
            ev0.c = c;
            ev0.p = c->cur;
            CB(c, &ev0);
        }
        c->busy = 0;
        if (e->sent == &c->fr0)
            avct_txKick(c);
        else
            avct_txKick2(c);
        break;
    case 2:
        if (c->cur != 0) {
            ev0.f8 = 1;
            ev0.code = 8;
            ev0.c = c;
            ev0.p = c->cur;
            CB(c, &ev0);
        }
        c->busy = 0;
        if (e->sent == &c->fr0)
            avct_txKick(c);
        else
            avct_txKick2(c);
        break;
    case 1:
        if (c->cur != 0) {
            ev0.f8 = 16;
            ev0.code = 7;
            ev0.c = c;
            ev0.p = c->cur;
            CB(c, &ev0);
        }
        c->busy = 0;
        if (e->sent == &c->fr0)
            avct_txKick(c);
        else
            avct_txKick2(c);
        break;
    case 3:
        switch (e->msg) {
        case 0:
            avct_rxCmd(c, e);
            break;
        case 2:
            if (e->cnt == 0)
                c->f100[1] = 0;
            avct_rxRsp(c, e);
            break;
        case 3:
            if (e->cnt == 0)
                c->f100[1] = 0;
            avct_rxRej(c, e);
            break;
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        avct_smDisconnect(&c->sm);
        break;
    }
    if (e->type != 0 && e->cnt != 0)
        c->f100[1] = 1;
    else
        c->f100[1] = 0;
}
