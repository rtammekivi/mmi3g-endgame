/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "opp.h"

struct bt_ioh *opp_open(const char *name, struct bt_handler *cb) __asm__("FUN_081de664");

struct bt_ioh *opp_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h;
    unsigned i;

    if (cb == 0)
        return 0;
    if (opp_active == 0)
        return 0;
    h = h_alloc();
    if (h != 0) {
        for (i = 0; i < 1 && opp_slot[i].used; i++)
            ;
        if (i == 1) {
            h_free(h);
            h = 0;
        } else {
            h->handler = (void *)i;
            opp_slot[i].used = 1;
            opp_slot[i].fn = (void *)cb->fn;
            opp_slot[i].ctx = cb->ctx;
            opp_slot[i].f12 = 1;
        }
    }
    return h;
}
