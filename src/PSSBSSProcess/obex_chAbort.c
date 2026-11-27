/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void obex_chAbort(struct obex *o) __asm__("FUN_081e4b40");

void obex_chAbort(struct obex *o)
{
    struct obex_ch *c = &o->ch;

    obex_chReset(c);
    c->lower = 0;
    c->flags &= 0xf3;
    c->cb(o, 5);
}
