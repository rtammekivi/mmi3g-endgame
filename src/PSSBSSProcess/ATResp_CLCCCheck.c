/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int ATResp_CLCCUnsol(struct GRemoteCtrl *grc) __asm__("FUN_0811b360");

void ATResp_CLCCCheck(struct GRemoteCtrl *grc) __asm__("FUN_0811b3a4");

void ATResp_CLCCCheck(struct GRemoteCtrl *grc)
{
    if (grc->data.fd44 == 0)
        ATResp_CLCCUnsol(grc);
}
