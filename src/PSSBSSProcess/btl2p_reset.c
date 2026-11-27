/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btl2p.h"

void btl2p_reset(void)
{
    struct btl2p_slot *s;

    for (s = btl2p_slots; s < btl2p_slots + 2; s++)
        s->p = 0;
}
