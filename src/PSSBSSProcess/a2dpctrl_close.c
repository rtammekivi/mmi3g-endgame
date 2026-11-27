/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

extern struct bt_handler a2dpctrl_handler __asm__("d_083b6c78");

int a2dpctrl_close(struct bt_ioh *h) __asm__("FUN_081d84e4");

int a2dpctrl_close(struct bt_ioh *h)
{
    int ret = 0;
    struct bt_handler *slot;

    if (h == 0)
        return -1;
    if (a2dp_srcActive == 0 && a2dp_sinkActive == 0)
        return 0;
    slot = h->handler;
    if (slot != &a2dpctrl_handler)
        ret = -1;
    else {
        slot->fn = 0;
        slot->ctx = 0;
        h_free(h);
    }
    return ret;
}
