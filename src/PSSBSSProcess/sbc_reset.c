/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

void sbc_reset(struct sbc *s)
{
    int z = 0;

    s->state = z;
    s->bitcount = z;
    s->need = z;
    s->have = z;
}
