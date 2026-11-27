/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hsp.h"

struct bt_ioh *hsp_open(const char *name, struct bt_handler *cb) __asm__("FUN_081ddc9c");

struct bt_ioh *hsp_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h;
    unsigned i;

    if (cb == 0)
        return 0;
    if (hsp_active == 0)
        return 0;
    h = h_alloc();
    if (h != 0) {
        for (i = 0; i < 1 && hsp_slot[i].used; i++)
            ;
        if (i == 1) {
            h_free(h);
            h = 0;
        } else {
            h->handler = (void *)i;
            hsp_slot[i].used = 1;
            hsp_slot[i].fn = (void *)cb->fn;
            hsp_slot[i].ctx = cb->ctx;
            hsp_slot[i].f12 = 2;
        }
    }
    return h;
}
