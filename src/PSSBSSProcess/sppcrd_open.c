/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppcrd.h"

struct bt_ioh *sppcrd_open(const char *name, struct bt_handler *cb) __asm__("FUN_081dffb8");

struct bt_ioh *sppcrd_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h;
    unsigned i;

    if (cb == 0)
        return 0;
    if (sppcrd_active == 0)
        return 0;
    h = h_alloc();
    if (h != 0) {
        for (i = 0; i < 1 && sppcrd_slot[i].used; i++)
            ;
        if (i == 1) {
            h_free(h);
            h = 0;
        } else {
            h->handler = (void *)i;
            sppcrd_slot[i].used = 1;
            sppcrd_slot[i].fn = (void *)cb->fn;
            sppcrd_slot[i].ctx = cb->ctx;
            sppcrd_slot[i].f12 = 2;
        }
    }
    return h;
}
