/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

int crdser_create(struct crdser **pp, int (*cb)(void *ev, void *ctx), void *ctx) __asm__("FUN_08211e00");

int crdser_create(struct crdser **pp, int (*cb)(void *ev, void *ctx), void *ctx)
{
    int ret = 0;
    struct crdser *s;

    if (pp == 0)
        return 3;
    if (cb == 0)
        return 3;
    if (*pp != 0)
        return 3;
    s = internStarRec_PAL_malloc(sizeof(struct crdser));
    *pp = s;
    if (s == 0)
        ret = 4;
    else {
        s->dl.prev = 0;
        s->event = crdser_event;
        s->dl.next = 0;
        s->cb = cb;
        s->ctx = ctx;
        s->fa0 = 0;
        s->port = 0;
        s->dev = 0;
        s->fac = 0;
        if (btport_create(&s->port, crdser_portEvent, s) != 0) {
            internStarRec_PAL_free(*pp);
            *pp = 0;
            ret = 5;
        }
    }
    return ret;
}
