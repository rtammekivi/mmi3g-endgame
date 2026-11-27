/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bthsdev.h"

struct bt_ioh *bths_open(const char *name, struct bt_handler *cb) __asm__("FUN_081dd250");

struct bt_ioh *bths_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h;
    unsigned i;

    if (cb == 0)
        return 0;
    if (bths_active == 0)
        return 0;
    h = h_alloc();
    if (h != 0) {
        for (i = 0; i < 2 && bths_slots[i].used; i++)
            ;
        if (i == 2) {
            h_free(h);
            h = 0;
        } else {
            h->handler = (void *)i;
            bths_slots[i].used = 1;
            bths_slots[i].fn = (void *)cb->fn;
            bths_slots[i].ctx = cb->ctx;
            bths_slots[i].f12 = 4;
        }
    }
    return h;
}
