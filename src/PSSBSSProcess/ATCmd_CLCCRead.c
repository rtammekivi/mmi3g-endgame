/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx;
int AT_Exec(struct ATCtx *at, unsigned int cmd) __asm__("FUN_08114c40");

int ATCmd_CLCCRead(struct ATCtx *at, void *arg) __asm__("FUN_08115768");

int ATCmd_CLCCRead(struct ATCtx *at, void *arg)
{
    return AT_Exec(at, 19);
}
