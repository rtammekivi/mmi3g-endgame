/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

void avdt_connClosed(struct avdt_conn *c, void *p, void *data) __asm__("FUN_0821f1a4");

void avdt_connClosed(struct avdt_conn *c, void *p, void *data)
{
    struct avdt_cev ev;

    c->state = 0;
    c->have = 0;
    ev.type = 3;
    c->fb8 = 0;
    c->busy = 0;
    ev.f14 = 0;
    ev.data = data;
    ev.len = 0xf0;
    ev.c = c;
    ev.p = p;
    c->cb(c, &ev);
}
