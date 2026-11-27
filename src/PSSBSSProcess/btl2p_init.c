/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btl2p.h"

int btl2p_init(void *ctx) __asm__("FUN_0820d184");
int btl2p_deinit(void) __asm__("FUN_0820d1ac");

int btl2p_init(void *ctx)
{
    if (ctx == 0)
        return 3;
    btl2p_ctx = ctx;
    btl2p_reset();
    return 0;
}

int btl2p_deinit(void)
{
    btl2p_reset();
    return 0;
}
