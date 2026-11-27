/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bthsdev.h"

struct bt_ioh *bthsctrl_open(const char *name, struct bt_handler *cb) __asm__("FUN_081dd550");

struct bt_ioh *bthsctrl_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h = 0;

    if (cb == 0)
        return 0;
    if (bths_active == 0)
        return 0;
    if (bthsctrl_handler.fn == 0) {
        h = h_alloc();
        if (h == 0)
            h_free(h);
        else {
            bthsctrl_handler.fn = cb->fn;
            bthsctrl_handler.ctx = cb->ctx;
            h->handler = cb->fn;
        }
    }
    return h;
}
