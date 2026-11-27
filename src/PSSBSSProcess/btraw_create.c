/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btraw.h"

int btraw_nop1(void) __asm__("FUN_08210478");
int btraw_nop2(void) __asm__("FUN_08210488");
int btraw_create(struct btraw **pp, void (*cb)(struct btraw_ev *ev, void *ctx), void *ctx) __asm__("FUN_08210498");

int btraw_nop1(void)
{
    return 0;
}

int btraw_nop2(void)
{
    return 0;
}

int btraw_create(struct btraw **pp, void (*cb)(struct btraw_ev *ev, void *ctx), void *ctx)
{
    struct btraw *c;
    int ret = 0;

    if (pp == 0)
        return 3;
    if (cb == 0)
        return 3;
    if (*pp != 0)
        return 3;
    c = internStarRec_PAL_calloc(1, sizeof(struct btraw));
    *pp = c;
    if (c == 0)
        ret = 4;
    else {
        c->dl.prev = 0;
        c->dl.next = 0;
        c->event = btraw_event;
        c->cb = cb;
        c->ctx = ctx;
        c->state = 0;
        c->link = 0;
        c->buf = 0;
    }
    return ret;
}

void btraw_notify(struct btraw *c, struct btraw_ev *ev)
{
    if (c->cb != 0)
        c->cb(ev, c->ctx);
}

int btraw_disconnect(struct btraw *c)
{
    int ret = 0;
    struct btraw_ev ev;

    if (c == 0)
        return 3;
    c->buf = 0;
    switch (c->state) {
    case 1:
        if (btraw_lnkDrop(c, c->link) != 0)
            ret = 5;
        break;
    case 0:
        break;
    case 2:
        if (btraw_lnkRelease(c, c->link, 19, 0) != 0)
            ret = 5;
        break;
    default:
        ret = 5;
        break;
    }
    if (ret == 0) {
        ev.code = 3;
        c->state = ret;
        c->link = ret;
        btraw_notify(c, &ev);
    }
    return ret;
}
