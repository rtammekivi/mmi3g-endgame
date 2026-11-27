/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

int btcli_connect(struct btcli *c, void *addr) __asm__("FUN_0820caec");

int btcli_connect(struct btcli *c, void *addr)
{
    int ret = 0;
    int r;
    struct btcli_ev ev;
    struct {
        unsigned char type;
        unsigned char f1;
        unsigned short f2;
    } req;

    if (c == 0)
        return 3;
    if (addr == 0)
        return 3;
    if (c->state != 0)
        ret = 5;
    else {
        c->state = 1;
        req.type = 1;
        req.f1 = 0;
        req.f2 = 0;
        r = btcli_lnkOpen(c, addr, (unsigned char *)&req, &c->link);
        switch (r) {
        case 0:
            ev.code = 7;
            ev.reason = 0;
            ev.cli = c;
            ev.link = c->link;
            btcli_event(&ev);
            break;
        case 2:
            break;
        default:
            c->state = 0;
            ret = 5;
            break;
        }
    }
    return ret;
}
