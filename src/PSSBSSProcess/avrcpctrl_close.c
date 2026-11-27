/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

extern int avrcp_ctActive __asm__("d_083b6cc4");
extern int avrcp_tgActive __asm__("d_083b6cc0");

extern struct bt_handler avrcpctrl_handler __asm__("d_083b6cd0");

int avrcpctrl_close(struct bt_ioh *h) __asm__("FUN_081db350");

int avrcpctrl_close(struct bt_ioh *h)
{
    int ret = 0;
    struct bt_handler *slot;

    if (h == 0)
        return -1;
    if (avrcp_ctActive == 0 && avrcp_tgActive == 0)
        return 0;
    slot = h->handler;
    if (slot != &avrcpctrl_handler)
        ret = -1;
    else {
        slot->fn = 0;
        slot->ctx = 0;
        h_free(h);
    }
    return ret;
}
