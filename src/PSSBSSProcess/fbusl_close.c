/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbus.h"

int fbusL2cap_close(struct fbus_cb *c) __asm__("FUN_0820d270");

int fbusl_close(struct bt_ioh *h) __asm__("FUN_081dda78");

int fbusl_close(struct bt_ioh *h)
{
    int ret = -1;
    struct fbus_cb *c;
    int r;

    if (h == 0)
        return -1;
    c = h->handler;
    r = fbusL2cap_close(c);
    if (r == 0) {
        internStarRec_PAL_free(c);
        h->handler = (void *)r;
        ret = 0;
        h_free(h);
    }
    return ret;
}
