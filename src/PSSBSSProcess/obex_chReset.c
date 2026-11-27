/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void obex_chReset(struct obex_ch *c)
{
    c->f26 = 0;
    c->f25 = 3;
    c->f20 = 0;
    c->f21 = 0;
    c->f24 = 1;
}
