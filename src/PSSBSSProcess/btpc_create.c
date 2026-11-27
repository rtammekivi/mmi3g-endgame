/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

int btpc_create(struct btpc **pp, int (*cb)(void *ev, void *ctx), void *ctx) __asm__("FUN_0820d648");

int btpc_create(struct btpc **pp, int (*cb)(void *ev, void *ctx), void *ctx)
{
    int ret = 0;
    struct btpc *p;

    if (pp == 0)
        return 3;
    if (cb == 0)
        return 3;
    if (*pp != 0)
        return 3;
    p = internStarRec_PAL_malloc(sizeof(struct btpc));
    *pp = p;
    if (p == 0)
        ret = 4;
    else {
        p->dl.prev = 0;
        p->event = btpc_event;
        p->dl.next = 0;
        p->cb = cb;
        p->ctx = ctx;
        p->state = 0;
        p->port = 0;
        p->fa8 = 0;
        p->fac = 0;
        if (btport_create(&p->port, btpc_portEvent, p) != 0) {
            internStarRec_PAL_free(*pp);
            *pp = 0;
            ret = 5;
        }
    }
    return ret;
}
