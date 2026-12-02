/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexevt.h"

void obex_connected(struct obex *o) __asm__("FUN_081e61b4");

static __inline__ void obex_srvEvent(struct obex *o, unsigned char *st)
{
    o->f230(st);
}

static __inline__ void obex_cliEvent(struct obex *o, unsigned char *st)
{
    o->f2a8(st);
}

void obex_connected(struct obex *o)
{
    unsigned char ev = 1;
    struct obex_ch *c = &o->ch;

    o->f17 = ev;
    if (c->flags & 2) {
        obex_evt.srv = o;
        *(volatile unsigned char *)&obex_btState = ev;
        obex_srvEvent(o, &obex_btState);
    } else {
        obex_evt.cli = o;
        obex_cliState = ev;
        obex_cliEvent(o, &obex_cliState);
    }
}
