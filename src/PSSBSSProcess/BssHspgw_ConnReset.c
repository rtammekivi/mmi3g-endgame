/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

void BssHspgw_ConnReset(struct BssHspgwConn *c)
{
    unsigned int i;

    if (c == 0)
        return;
    c->used = 0;
    c->connected = 0;
    c->io = 0;
    c->f48 = 1;
    c->f40 = 0;
    c->f44 = 0;
    c->f3c = 0;
    c->dest = 0;
    internStarRec_PAL_free(c->dest);
    c->dest = 0;
    internStarRec_PAL_free(c->f3c);
    c->f3c = 0;
    for (i = 0; i < 8; i++) {
        if (c->entry[i] != 0)
            c->entry[i] = 0;
    }
    BssHspgw_ClearQueue(c);
}
