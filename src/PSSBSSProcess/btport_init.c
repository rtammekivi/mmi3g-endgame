/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int btport_init(void *ctx) __asm__("FUN_0820b744");
int btport_nop(void) __asm__("FUN_0820b764");

int btport_init(void *ctx)
{
    if (ctx == 0)
        return 3;
    btport_ctx = ctx;
    return 0;
}

int btport_nop(void)
{
    return 0;
}
