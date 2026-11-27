/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

int btcli_release(struct btcli *c) __asm__("FUN_0820c9f0");

int btcli_release(struct btcli *c)
{
    struct btcli_ev ev;
    int r;

    r = btcli_lnkRelease(c, c->link, 19, 0);
    if (r == 0) {
        ev.code = 6;
        ev.reason = 22;
        ev.cli = c;
        ev.link = c->link;
        ev.status = r;
        btcli_event(&ev);
    }
    return r;
}
