/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

void ATResp_RING(struct GRemoteCtrl *grc) __asm__("FUN_0811b5c0");

void ATResp_RINGStart(struct GRemoteCtrl *grc) __asm__("FUN_0811b5fc");

void ATResp_RINGStart(struct GRemoteCtrl *grc)
{
    ATResp_RING(grc);
}
