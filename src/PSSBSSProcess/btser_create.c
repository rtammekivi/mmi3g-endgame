/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

int btser_create(struct btser **pp, int (*cb)(void *ev, void *ctx), void *ctx) __asm__("FUN_0820be2c");

int btser_create(struct btser **pp, int (*cb)(void *ev, void *ctx), void *ctx)
{
    int ret = 0;
    struct btser *s;

    if (pp == 0)
        return 3;
    if (cb == 0)
        return 3;
    if (*pp != 0)
        return 3;
    s = internStarRec_PAL_malloc(sizeof(struct btser));
    *pp = s;
    if (s == 0)
        ret = 4;
    else {
        s->dl.prev = 0;
        s->event = btser_event;
        s->dl.next = 0;
        s->cb = cb;
        s->ctx = ctx;
        s->fa0 = 0;
        s->port = 0;
        s->dev = 0;
        s->fac = 0;
        if (btport_create(&s->port, btser_portEvent, s) != 0) {
            internStarRec_PAL_free(*pp);
            *pp = 0;
            ret = 5;
        }
    }
    return ret;
}
