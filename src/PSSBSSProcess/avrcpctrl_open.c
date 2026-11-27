/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

extern int avrcp_ctActive __asm__("d_083b6cc4");
extern int avrcp_tgActive __asm__("d_083b6cc0");

extern struct bt_handler avrcpctrl_handler __asm__("d_083b6cd0");

struct bt_ioh *avrcpctrl_open(const char *name, struct bt_handler *cb) __asm__("FUN_081db2dc");

struct bt_ioh *avrcpctrl_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h = 0;

    if (cb == 0)
        return 0;
    if (avrcp_ctActive == 0 && avrcp_tgActive == 0)
        return 0;
    if (avrcpctrl_handler.fn == 0) {
        h = h_alloc();
        if (h == 0)
            h_free(h);
        else {
            avrcpctrl_handler.fn = cb->fn;
            avrcpctrl_handler.ctx = cb->ctx;
            h->handler = &avrcpctrl_handler;
        }
    }
    return h;
}
