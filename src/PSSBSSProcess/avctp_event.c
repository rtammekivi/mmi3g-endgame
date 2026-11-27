/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

void avctp_event(struct avctp *c, unsigned char type) __asm__("FUN_0821fdf4");

void avctp_event(struct avctp *c, unsigned char type)
{
    struct avctp_ev ev;

    ev.c = c;
    ev.u.key = c->tkey;
    ev.type = type;
    c->cb(c, &ev);
    if (c->trc != 10 && c->trc != 8)
        c->trc = 9;
    if (type == 12)
        c->tkey = 0xff;
}
