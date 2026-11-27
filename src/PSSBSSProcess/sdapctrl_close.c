/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

int sdapctrl_close(struct bt_ioh *h) __asm__("FUN_081df038");

int sdapctrl_close(struct bt_ioh *h)
{
    int ret = 0;

    if (h == 0)
        return -1;
    if (sdap_active == 0)
        return -1;
    if (h->handler != sdapctrl_handler.fn)
        ret = -1;
    else {
        sdapctrl_handler.fn = 0;
        sdapctrl_handler.ctx = 0;
        h_free(h);
    }
    return ret;
}
