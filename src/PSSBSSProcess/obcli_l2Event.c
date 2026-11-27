/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

int bt_l2Disconnect(void *ch) __asm__("FUN_081f3dbc");
int obcli_abort(struct obcli *c) __asm__("FUN_08225c64");
void obcli_report(struct obcli *c, unsigned char id, int st, void *data, int len) __asm__("FUN_082263d4");
int obcli_l2Retry(void *ch, void *addr) __asm__("FUN_08226638");
void obcli_l2Event(struct obcli *c, unsigned char *ev) __asm__("FUN_08225ee8");

void obcli_l2Event(struct obcli *c, unsigned char *ev)
{
    switch (ev[0x120]) {
    case 4:
        if (ev[4] != 0)
            goto drop;
        obcli_report(c, 0x82, 0, c->f8, 0xf0);
        break;
    case 8:
        if (!(c->f290 & 4))
            goto drop;
        c->f290 &= 0x7ffb;
        obcli_report(c, 0x85, 0, ev, 0x124);
        break;
    case 6:
        if (!(c->f290 & 8))
            goto drop;
        c->f290 &= 0x7ff7;
        obcli_report(c, 0x84, 0, ev, 0x124);
        break;
    case 10:
        if (!(c->f290 & 0x20))
            goto drop;
        c->f290 &= 0x7fdf;
        obcli_report(c, 0x86, 0, ev, 0x124);
        break;
    case 12:
        if (!(c->f290 & 0x10))
            goto drop;
        c->f290 &= 0x7fef;
        if (ev[0] == 0)
            obcli_abort(c);
        obcli_report(c, 0x87, 0, ev, 0x124);
        break;
    case 14:
        if (!(c->f290 & 0x40))
            goto drop;
        c->f290 &= 0x7fbf;
        if (ev[0] == 0)
            obcli_abort(c);
        obcli_report(c, 0x88, 0, ev, 0x124);
        break;
    case 16:
        if (!(c->f290 & 0x80))
            goto drop;
        c->f290 &= 0x7f7f;
        obcli_report(c, 0x89, 0, ev, 0x124);
        break;
    case 17:
        obcli_report(c, 0x8a, 0, ev, 0x124);
        break;
    case 20:
        if (c->f288 != 0) {
            obcli_l2Retry(c->f120, c->fc);
            return;
        }
        c->f12e = 0;
        return;
    default:
    drop:
        bt_l2Disconnect(c->fc);
        return;
    }
}
