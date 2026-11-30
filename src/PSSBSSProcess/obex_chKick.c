/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_xfer(struct obex *o, unsigned char op) __asm__("FUN_081e465c");
void obex_chKick(struct obex *o) __asm__("FUN_081e4a9c");

void obex_chKick(struct obex *o)
{
    struct obex_ch *c = &o->ch;
    unsigned char st = c->f20;

    if (st != 0)
        return;
    if ((c->flags & 1) && c->f2c != 0) {
        c->f22 = 0xff;
        obex_xfer(o, (signed char)c->f22);
        c->f2c = st;
    }
    if (c->flags & 2) {
        if (c->flags & 16) {
            c->flags &= ~16;
            c->cb(o, 4);
        } else {
            c->f24 = 3;
            if (c->f21 != 0x90) {
                obex_chReset(c);
                c->cb(o, 6);
            }
        }
    }
}
