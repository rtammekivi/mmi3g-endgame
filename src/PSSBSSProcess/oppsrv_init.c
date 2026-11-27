/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppsrv.h"

int oppsrv_init(void *ctx) __asm__("FUN_0820fe5c");
int oppsrv_deinit(void) __asm__("FUN_0820fe94");

int oppsrv_init(void *ctx)
{
    oppsrv_ctx = ctx;
    oppsrv_ops.connect = oppsrv_connectCb;
    oppsrv_ops.put = oppsrv_put;
    oppsrv_ops.get = oppsrv_getCb;
    return 0;
}

int oppsrv_deinit(void)
{
    return 0;
}
