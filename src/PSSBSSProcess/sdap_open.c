/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

struct bt_ioh *sdap_open(const char *name, struct bt_handler *cb) __asm__("FUN_081dece0");

struct bt_ioh *sdap_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h = 0;
    unsigned i;

    if (cb == 0)
        return 0;
    if (sdap_active == 0)
        return 0;
    for (i = 0; i < 2 && sdap_conns[i].state; i++)
        ;
    if (i == 2)
        return h;
    h = h_alloc();
    if (h != 0) {
        h->handler = (void *)i;
        sdap_conns[i].state = 1;
        sdap_conns[i].fn = (void *)cb->fn;
        sdap_conns[i].ctx = cb->ctx;
        sdap_conns[i].f98 = 0;
        sdap_conns[i].fa0[0] = 0;
        sdap_conns[i].info = 0;
        sdap_conns[i].f4cc = 0;
    }
    return h;
}
