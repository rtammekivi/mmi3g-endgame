/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetF90(struct GRemoteCtrl *grc) __asm__("FUN_081077f6");
void ATResp_CIMI(struct GRemoteCtrl *grc) __asm__("FUN_0811b4b8");

void ATResp_CIMICheck(struct GRemoteCtrl *grc) __asm__("FUN_0811b538");

void ATResp_CIMICheck(struct GRemoteCtrl *grc)
{
    if (grc->data.f308 == 3 && grc->data.f310 == 2 && GRemoteCtrl_GetF90(grc) != 0)
        ATResp_CIMI(grc);
}
