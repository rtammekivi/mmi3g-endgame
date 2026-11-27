/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

int btpc_init(void *ctx) __asm__("FUN_0820d610");
int btpc_nop(void) __asm__("FUN_0820d638");

int btpc_init(void *ctx)
{
    if (ctx == 0)
        return 3;
    btpc_flag = 0;
    btpc_ctx = ctx;
    return 0;
}

int btpc_nop(void)
{
    return 0;
}
