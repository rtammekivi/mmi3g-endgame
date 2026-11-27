/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

int btcli_create(struct btcli **pp, int (*cb)(void *ev, void *ctx), void *ctx) __asm__("FUN_0820ca7c");

int btcli_create(struct btcli **pp, int (*cb)(void *ev, void *ctx), void *ctx)
{
    struct btcli *c;
    int ret = 0;

    if (pp == 0)
        return 3;
    if (*pp != 0)
        return 3;
    if (cb == 0)
        return 3;
    c = internStarRec_PAL_malloc(sizeof(struct btcli));
    *pp = c;
    if (c == 0)
        ret = 4;
    else {
        c->dl.prev = 0;
        c->event = btcli_event;
        c->dl.next = 0;
        c->cb = cb;
        c->ctx = ctx;
        c->state = 0;
        c->link = 0;
        c->srv = 0;
    }
    return ret;
}
