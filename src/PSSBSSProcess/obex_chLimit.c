/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

unsigned short obex_chLimit(struct obex_ch *c, unsigned char mode)
{
    unsigned short n;

    if (c->flags & 4)
        n = c->fe - 3;
    else
        n = 0xfc;
    if (mode == 0)
        n -= 4;
    else if (mode == 5) {
        if (c->flags & 1)
            n -= 2;
    }
    return n;
}
