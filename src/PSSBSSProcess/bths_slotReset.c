/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bthsdev.h"

void bths_slotReset(struct bths_slot *s)
{
    s->used = 0;
    s->fn = 0;
    s->ctx = 0;
    s->f12 = 4;
}
