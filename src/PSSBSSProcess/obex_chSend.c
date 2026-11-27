/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_chSend(struct obex *o, unsigned char op, unsigned char kind) __asm__("FUN_081e4a20");

int obex_chSend(struct obex *o, unsigned char op, unsigned char kind)
{
    struct obex_ch *c = &o->ch;

    if (c->f20 != 0 || (c->flags & 8))
        return 11;
    c->f20 = kind;
    c->f21 = op;
    return obex_run(o);
}
