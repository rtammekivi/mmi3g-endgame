/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

int btcli_disconnect(struct btcli *c)
{
    struct btcli_uev ev;
    int ret = 0;

    if (c == 0)
        return 3;
    switch (c->state) {
    case 1:
        if (btcli_lnkDrop(c, c->link) != 0) {
            ret = 5;
            break;
        }
        c->state = 0;
    case 0:
        ev.code = 2;
        btcli_notify(c, &ev, c->ctx);
        break;
    case 2:
    case 4:
        if (bt_chResume(&c->ch) != 2) {
            ret = 5;
            break;
        }
        c->state = 3;
    case 3:
        break;
    }
    return ret;
}
