/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbus.h"

int fbusRfcomm_close(struct fbus_cb *c) __asm__("FUN_0820cc0c");

int fbus_close(struct bt_ioh *h) __asm__("FUN_081dd8c0");

int fbus_close(struct bt_ioh *h)
{
    struct fbus_cb *c;

    if (h == 0)
        return -1;
    c = h->handler;
    fbusRfcomm_close(c);
    internStarRec_PAL_free(c);
    h->handler = 0;
    h_free(h);
    return 0;
}
