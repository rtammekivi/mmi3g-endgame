/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bthsdev.h"

int bthsctrl_close(struct bt_ioh *h) __asm__("FUN_081dd5bc");

int bthsctrl_close(struct bt_ioh *h)
{
    int ret = 0;

    if (h == 0)
        return -1;
    if (bths_active == 0)
        return 0;
    if (h->handler != bthsctrl_handler.fn)
        ret = -1;
    else {
        bthsctrl_handler.fn = 0;
        bthsctrl_handler.ctx = 0;
        h_free(h);
    }
    return ret;
}
