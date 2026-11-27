/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btl2p.h"

int btl2p_destroy(struct btl2p **pp) __asm__("FUN_0820d270");

static struct btl2p_slot *btl2p_slotFind(struct btl2p *p)
{
    struct btl2p_slot *s;

    for (s = btl2p_slots; s < btl2p_slots + 2; s++)
        if (p == s->p)
            return s;
    return 0;
}

int btl2p_destroy(struct btl2p **pp)
{
    struct btl2p_slot *s;
    int ret = 5;

    if (pp == 0)
        return 3;
    if (*pp == 0)
        return 3;
    if ((*pp)->state == 0) {
        s = btl2p_slotFind(*pp);
        if (s != 0)
            s->p = 0;
        internStarRec_PAL_free(*pp);
        *pp = 0;
        ret = 0;
    }
    return ret;
}
