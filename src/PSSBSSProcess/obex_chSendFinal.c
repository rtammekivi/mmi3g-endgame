/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_chSendFinal(struct obex *o, unsigned char op, unsigned char kind) __asm__("FUN_081e4a64");

int obex_chSendFinal(struct obex *o, unsigned char op, unsigned char kind)
{
    struct obex_ch *c = &o->ch;

    c->f20 = kind;
    c->f22 = op;
    __asm__ volatile ("" : : "r" (op));
    return obex_run(o);
}
