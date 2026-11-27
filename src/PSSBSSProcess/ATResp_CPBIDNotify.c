/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetF8c(struct GRemoteCtrl *grc) __asm__("FUN_0810784a");
int ATResp_CPBIDList(struct GRemoteCtrl *grc) __asm__("FUN_08119de4");

void ATResp_CPBIDNotify(struct GRemoteCtrl *grc) __asm__("FUN_08119e78");

void ATResp_CPBIDNotify(struct GRemoteCtrl *grc)
{
    if (grc->data.f308 == 3 && grc->data.f310 == 2 && GRemoteCtrl_GetF8c(grc) != 0)
        ATResp_CPBIDList(grc);
}
