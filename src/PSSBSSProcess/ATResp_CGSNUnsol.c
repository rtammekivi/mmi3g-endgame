/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetF94(struct GRemoteCtrl *grc) __asm__("FUN_08107820");
int ATResp_CGSN(struct GRemoteCtrl *grc) __asm__("FUN_08119524");

void ATResp_CGSNUnsol(struct GRemoteCtrl *grc) __asm__("FUN_081195d0");

void ATResp_CGSNUnsol(struct GRemoteCtrl *grc)
{
    if (GRemoteCtrl_GetF94(grc) != 0)
        ATResp_CGSN(grc);
}
