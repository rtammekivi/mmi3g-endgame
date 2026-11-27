/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

int btcli_init(void *ctx) __asm__("FUN_0820ca4c");
int btcli_nop2(void) __asm__("FUN_0820ca6c");

int btcli_init(void *ctx)
{
    if (ctx == 0)
        return 3;
    btcli_ctx = ctx;
    return 0;
}

int btcli_nop2(void)
{
    return 0;
}
