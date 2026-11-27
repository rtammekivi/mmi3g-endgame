/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avct.h"

void avct_hIdle(struct avct_sm *s, struct avct_ev *e) __asm__("FUN_0821b3f4");
void avct_hConnecting(struct avct_sm *s, struct avct_ev *e) __asm__("FUN_0821b438");
void avct_hAccepting(struct avct_sm *s, struct avct_ev *e) __asm__("FUN_0821b484");
void avct_hOpen(struct avct_sm *s, struct avct_ev *e) __asm__("FUN_0821b4d0");
void avct_hOpen2(struct avct_sm *s, struct avct_ev *e) __asm__("FUN_0821b50c");
void avct_hConnected(struct avct_sm *s, struct avct_ev *e) __asm__("FUN_0821b548");
void avct_smInit(void) __asm__("FUN_0821b5a8");
struct avct_chan *avct_find(void *p) __asm__("FUN_0821b5ec");
struct avct_chan *avct_findIdle(void) __asm__("FUN_0821b620");

void avct_hIdle(struct avct_sm *s, struct avct_ev *e)
{
    struct avct_msg m;

    switch (e->type) {
    case 1:
        s->p = e->p;
        m.type = 2;
        m.p = s->p;
        s->cb(s, &m);
        break;
    case 4:
        avct_smClose(s);
        break;
    }
}

void avct_hConnecting(struct avct_sm *s, struct avct_ev *e)
{
    struct avct_msg m;

    switch (e->type) {
    case 2:
        s->state = 5;
        s->p = e->p;
        m.type = 1;
        m.p = s->p;
        s->cb(s, &m);
        break;
    case 4:
        avct_smClose(s);
        break;
    }
}

void avct_hAccepting(struct avct_sm *s, struct avct_ev *e)
{
    struct avct_msg m;

    switch (e->type) {
    case 2:
        s->state = 5;
        s->p = e->p;
        m.type = 1;
        m.p = s->p;
        s->cb(s, &m);
        break;
    case 4:
        avct_smClose(s);
        break;
    }
}

void avct_hOpen(struct avct_sm *s, struct avct_ev *e)
{
    struct avct_msg m;

    switch (e->type) {
    case 4:
        avct_smClose(s);
        break;
    case 6:
        m.type = 4;
        s->cb(s, &m);
        break;
    }
}

void avct_hOpen2(struct avct_sm *s, struct avct_ev *e)
{
    struct avct_msg m;

    switch (e->type) {
    case 4:
        avct_smClose(s);
        break;
    case 6:
        m.type = 4;
        s->cb(s, &m);
        break;
    }
}

void avct_hConnected(struct avct_sm *s, struct avct_ev *e)
{
    struct avct_msg m;

    switch (e->type) {
    case 4:
        avct_smClose(s);
        break;
    case 6:
        m.type = 4;
        s->cb(s, &m);
        break;
    case 5:
        m.type = 5;
        m.f2 = e->fc;
        m.p = e->f10;
        s->cb(s, &m);
        break;
    }
}

void avct_smInit(void)
{
    avct.h[0] = avct_hIdle;
    avct.h[1] = avct_hConnecting;
    avct.h[2] = avct_hAccepting;
    avct.h[3] = avct_hOpen;
    avct.h[4] = avct_hOpen2;
    avct.h[5] = avct_hConnected;
}

struct avct_chan *avct_find(void *p)
{
    struct dl *n;

    for (n = avct.chans.next; n != &avct.chans; n = n->next)
        if (((struct avct_chan *)n)->sm.p == p)
            break;
    if (n == &avct.chans)
        n = 0;
    return (struct avct_chan *)n;
}

struct avct_chan *avct_findIdle(void)
{
    struct dl *n;

    for (n = avct.chans.next; n != &avct.chans; n = n->next)
        if (((struct avct_chan *)n)->sm.state == 0)
            break;
    if (n == &avct.chans)
        n = 0;
    return (struct avct_chan *)n;
}
