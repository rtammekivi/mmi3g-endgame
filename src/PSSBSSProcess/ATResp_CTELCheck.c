/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetF98(struct GRemoteCtrl *grc) __asm__("FUN_081076ba");
void ATResp_CTEL(struct GRemoteCtrl *grc) __asm__("FUN_081198c0");

void ATResp_CTELCheck(struct GRemoteCtrl *grc) __asm__("FUN_0811b044");

void ATResp_CTELCheck(struct GRemoteCtrl *grc)
{
    if (GRemoteCtrl_GetF98(grc) != 0)
        ATResp_CTEL(grc);
}
