/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

unsigned short obex_space(struct obex *o) __asm__("FUN_081e4018");

unsigned short obex_space(struct obex *o)
{
    unsigned short n;
    unsigned short m;
    struct obex_ch *c;

    obex_lock();
    c = &o->ch;
    n = obex_chLimit(c, 0);
    if (c->flags & 2)
        n -= o->f242;
    m = n < o->f14 ? n : o->f14;
    n = m - o->f124;
    obex_unlock();
    return n;
}
