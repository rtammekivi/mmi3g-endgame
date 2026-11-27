/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbus.h"

int fbusL2cap_forward(void *ev, struct fbus_cb *cb) __asm__("FUN_081dd9a4");

int fbusL2cap_forward(void *ev, struct fbus_cb *cb)
{
    int ret = 1;

    if (cb->fn)
        ret = cb->fn(ev, cb->ctx);
    return ret;
}
