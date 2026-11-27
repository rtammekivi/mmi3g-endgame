/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

struct bt_ioh *a2dp_open(const char *name, struct bt_handler *cb) __asm__("FUN_081d7c10");

struct bt_ioh *a2dp_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h;
    struct bt_handler *slot;
    int c;

    h = h_alloc();
    if (h == 0)
        return 0;
    if (name == 0)
        return 0;
    if (cb == 0)
        return 0;
    c = name[3];
    if ((unsigned)(c - '0') > 2)
        return 0;
    slot = &bt_handlers.e[c - '0'];
    h->handler = slot;
    bt_handlers.pad[1]++;
    if (cb->fn) {
        slot->fn = cb->fn;
        slot->ctx = cb->ctx;
    }
    return h;
}
