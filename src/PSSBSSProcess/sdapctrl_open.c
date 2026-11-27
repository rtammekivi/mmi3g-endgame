/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

struct bt_ioh *sdapctrl_open(const char *name, struct bt_handler *cb) __asm__("FUN_081defcc");

struct bt_ioh *sdapctrl_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h = 0;

    if (cb == 0)
        return 0;
    if (sdap_active == 0)
        return 0;
    if (sdapctrl_handler.fn == 0) {
        h = h_alloc();
        if (h == 0)
            h_free(h);
        else {
            sdapctrl_handler.fn = cb->fn;
            sdapctrl_handler.ctx = cb->ctx;
            h->handler = cb->fn;
        }
    }
    return h;
}
