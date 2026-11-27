/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbus.h"

int irmc_disconnect(struct fbus_cb *c) __asm__("FUN_0820ef10");

int irmc_close(struct bt_ioh *h) __asm__("FUN_081de40c");

int irmc_close(struct bt_ioh *h)
{
    struct fbus_cb *c;

    if (h == 0)
        return -1;
    c = h->handler;
    irmc_disconnect(c);
    internStarRec_PAL_free(c);
    h->handler = 0;
    h_free(h);
    return 0;
}
