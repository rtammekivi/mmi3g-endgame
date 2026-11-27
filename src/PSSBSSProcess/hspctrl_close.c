/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hsp.h"

int hspctrl_close(struct bt_ioh *h) __asm__("FUN_081de0b8");

int hspctrl_close(struct bt_ioh *h)
{
    int ret = 0;

    if (h == 0)
        return -1;
    if (hsp_active == 0)
        return -1;
    if (h->handler != hspctrl_handler.fn)
        ret = -1;
    else {
        hspctrl_handler.fn = 0;
        hspctrl_handler.ctx = 0;
        h_free(h);
    }
    return ret;
}
