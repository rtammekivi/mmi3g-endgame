/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int bt_l2Disconnect(void *ch) __asm__("FUN_081f3dbc");
int obcli_l2Connect(void *ch, void *addr, int a, int b, int c, unsigned char *opt, int d, int e, int f) __asm__("FUN_082264a4");
void obcli_report(struct obcli *c, unsigned char id, int st, void *data, int len) __asm__("FUN_082263d4");
int obcli_l2Retry(void *ch, void *addr) __asm__("FUN_08226638");
void obcli_l2Conf(struct obcli *c, unsigned char *ev) __asm__("FUN_082260b0");

void obcli_l2Conf(struct obcli *c, unsigned char *ev)
{
    unsigned char mtu[2];

    switch (ev[0x120]) {
    case 1:
        if (ev[0x122] == 0) {
            c->f290 |= 2;
            break;
        }
        if ((*(unsigned int *)&ev[0x120] & 0xffff00) != 0x20200)
            goto drop;
        be16_put(mtu, *(unsigned short *)&ev[4]);
        c->f28a = *(unsigned short *)&ev[4];
        obcli_l2Connect(c->f120, c->fc, 0, 0, 2, mtu, 0, 0, 0);
        break;
    case 0x11:
        if (!(c->f290 & 2))
            goto drop;
        c->f290 &= ~2;
        if (ev[4] != 1) {
            c->f292 = 1;
            obcli_report(c, 0x81, 0, c->f8, 0xf0);
            break;
        }
        obcli_l2Connect(c->f120, c->fc, 7, 0, 0, 0, 0, 0, 0);
        c->f290 |= 4;
        break;
    case 8:
        if (!(c->f290 & 4))
            goto drop;
        obcli_report(c, 0x85, 0, ev, 0x124);
        c->f290 &= ~4;
        c->f292 = 1;
        obcli_report(c, 0x81, 0, c->f8, 0xf0);
        break;
    case 0x14:
        if (c->f288 != 0) {
            obcli_l2Retry(c->f120, c->fc);
            return;
        }
        c->f12e = 0;
        break;
    default:
    drop:
        bt_l2Disconnect(c->fc);
        break;
    }
}
