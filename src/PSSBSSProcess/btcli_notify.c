/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

int btcli_notify(struct btcli *c, struct btcli_uev *ev, void *ctx)
{
    int ret = 1;

    if (c->cb != 0)
        ret = c->cb(ev, ctx);
    return ret;
}

void btcli_nop(void) __asm__("FUN_0820c82c");

void btcli_nop(void)
{
}
