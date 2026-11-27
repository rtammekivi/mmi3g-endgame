/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "opp.h"

int oppctrl_close(struct bt_ioh *h) __asm__("FUN_081de7c0");

int oppctrl_close(struct bt_ioh *h)
{
    int ret = 0;

    if (h == 0)
        return -1;
    if (opp_active == 0)
        return 0;
    if (h->handler != oppctrl_handler.fn)
        ret = -1;
    else {
        oppctrl_handler.fn = 0;
        oppctrl_handler.ctx = 0;
        h_free(h);
    }
    return ret;
}
