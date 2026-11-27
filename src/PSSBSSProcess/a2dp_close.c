/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

int a2dp_close(struct bt_ioh *h) __asm__("FUN_081d7c7c");

int a2dp_close(struct bt_ioh *h)
{
    int ret = 0;
    struct bt_handler *slot = h->handler;

    if (h == 0)
        return -1;
    if (bt_handlers.pad[1] == 0)
        return -1;
    slot->fn = 0;
    bt_handlers.pad[1]--;
    slot->ctx = 0;
    h_free(h);
    return ret;
}
