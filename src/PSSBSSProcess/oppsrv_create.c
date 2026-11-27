/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppsrv.h"

void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
int oppsrv_create(struct oppsrv **pp, int (*cb)(struct oppsrv_ev *ev, void *ctx), void *ctx) __asm__("FUN_0820fea4");

int oppsrv_create(struct oppsrv **pp, int (*cb)(struct oppsrv_ev *ev, void *ctx), void *ctx)
{
    struct oppsrv *p;
    int ret = 0;

    if (pp == 0)
        return 3;
    if (cb == 0)
        return 3;
    if (*pp != 0)
        return 3;
    p = internStarRec_PAL_malloc(sizeof(struct oppsrv));
    *pp = p;
    if (p == 0)
        ret = 4;
    else {
        p->cb = cb;
        p->name[0] = 0;
        p->ctx = ctx;
        p->state = 0;
        (*pp)->ev.code = 0;
        (*pp)->active = 0;
        (*pp)->st = 2;
    }
    return ret;
}
