/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbus.h"

int irmc_forward(void *ev, struct fbus_cb *cb) __asm__("FUN_081de2c0");

int irmc_forward(void *ev, struct fbus_cb *cb)
{
    int ret = 1;

    if (cb->fn)
        ret = cb->fn(ev, cb->ctx);
    return ret;
}
