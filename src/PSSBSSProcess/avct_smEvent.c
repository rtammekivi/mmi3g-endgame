/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avct.h"

struct avct_chEv {
    unsigned char code;
    struct avct_chan *c;
    int f8;
    void *p;
};

void avdt_chOpen(void *ch, unsigned short cid, void (*cb)(void), int tmo) __asm__("FUN_08222afc");
void avdt_chClose(void *ch) __asm__("FUN_08222b44");
void avdt_chFlush(void *ch) __asm__("FUN_08222ff0");
void avdt_chRecv(void *ch, void *p, unsigned short n, int f) __asm__("FUN_08222b74");
void avct_chEvent(void) __asm__("FUN_0821b9a8");

void avct_smEvent(struct avct_sm *s, struct avct_msg *m) __asm__("FUN_0821bd94");

void avct_smEvent(struct avct_sm *s, struct avct_msg *m)
{
    struct avct_chan *c = (struct avct_chan *)((char *)s - 16);
    struct avct_chEv ev;

    switch (m->type) {
    case 1:
        c->f100[1] = 0;
        c->busy = 0;
        avdt_chOpen(c->l2, c->sm.f0, avct_chEvent, 10000);
        ev.code = 1;
        goto send;
    case 2:
        ev.code = 2;
    send:
        ev.c = c;
        ev.p = m->p;
        ((void (*)(struct avct_chan *, struct avct_chEv *))c->cb)(c, &ev);
        break;
    case 3:
        avdt_chClose(c->l2);
        c->f100[1] = 0;
        c->busy = 0;
        ev.code = 3;
        ev.c = c;
        ev.p = m->p;
        ((void (*)(struct avct_chan *, struct avct_chEv *))c->cb)(c, &ev);
        break;
    case 4:
        avdt_chFlush(c->l2);
        break;
    case 5:
        avdt_chRecv(c->l2, m->p, m->f2, 2);
        break;
    }
}
