/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btl2p.h"

int btl2p_create(struct btl2p **pp, int (*cb)(void *ev, void *ctx), void *ctx) __asm__("FUN_0820d1c4");

static struct btl2p_slot *btl2p_slotFree(void)
{
    struct btl2p_slot *s;

    for (s = btl2p_slots; s < btl2p_slots + 2; s++)
        if (s->p == 0)
            return s;
    return 0;
}

int btl2p_create(struct btl2p **pp, int (*cb)(void *ev, void *ctx), void *ctx)
{
    struct btl2p_slot *s;
    struct btl2p *p;
    int ret;

    if (pp == 0)
        ret = 3;
    else if (*pp != 0)
        ret = 3;
    else if (cb == 0)
        ret = 3;
    else {
        s = btl2p_slotFree();
        if (s == 0)
            ret = 4;
        else {
            *pp = internStarRec_PAL_malloc(sizeof(struct btl2p));
            if (*pp == 0)
                ret = 4;
            else {
                s->p = *pp;
                p = *pp;
                p->event = btl2p_event;
                p->dl.prev = 0;
                p->dl.next = 0;
                p->cb = cb;
                p->ctx = ctx;
                p->state = 0;
                p->link = 0;
                p->cid = p->fa8 = 0;
                p->slot = s->ref;
                ret = 0;
            }
        }
    }
    return ret;
}
