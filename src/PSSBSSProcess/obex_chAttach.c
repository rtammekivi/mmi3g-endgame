/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_chAttach(struct obex_ch *c, struct obex_lower *l) __asm__("FUN_081e4b80");

int obex_chAttach(struct obex_ch *c, struct obex_lower *l)
{
    if (c->lower)
        return 0;
    c->lower = l;
    obex_chReset(c);
    return 1;
}
