/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexevt.h"

void obex_closed(struct obex *o) __asm__("FUN_081e4b40");

void obex_disconnected(struct obex *o, unsigned char reason) __asm__("FUN_081e6208");

static __inline__ void obex_down(struct obex *o, unsigned char reason)
{
    struct obex_ch *c = &o->ch;

    if (c->flags & 1)
        obex_evt.cli = o;
    if (c->flags & 2) {
        obex_closed(o);
        return;
    }
    if (reason == 2 || reason == 3) {
        c->lower = 0;
        if (c->flags & 1) {
            if (reason == 2)
                obex_cliState = 7;
            else
                obex_cliState = 6;
            o->f2a8(&obex_cliState);
        }
    } else {
        obex_closed(o);
        if (c->flags & 1) {
            obex_cliState = 2;
            if (o->f2a8)
                o->f2a8(&obex_cliState);
        }
    }
}

void obex_disconnected(struct obex *o, unsigned char reason)
{
    o->f17 = 0;
    o->f16 = 0;
    obex_down(o, reason);
}
