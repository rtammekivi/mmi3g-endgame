/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

extern struct bt_handler a2dpctrl_handler __asm__("d_083b6c78");

struct bt_ioh *a2dpctrl_open(const char *name, struct bt_handler *cb) __asm__("FUN_081d8470");

struct bt_ioh *a2dpctrl_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h = 0;

    if (cb == 0)
        return 0;
    if (a2dp_srcActive == 0 && a2dp_sinkActive == 0)
        return 0;
    if (a2dpctrl_handler.fn == 0) {
        h = h_alloc();
        if (h == 0)
            h_free(h);
        else {
            a2dpctrl_handler.fn = cb->fn;
            a2dpctrl_handler.ctx = cb->ctx;
            h->handler = &a2dpctrl_handler;
        }
    }
    return h;
}
