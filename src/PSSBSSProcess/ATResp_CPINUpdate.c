/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int ATResp_CPIN(struct GRemoteCtrl *grc) __asm__("FUN_0811b078");

void ATResp_CPINUpdate(struct GRemoteCtrl *grc) __asm__("FUN_0811b114");

void ATResp_CPINUpdate(struct GRemoteCtrl *grc)
{
    if (grc->cfg.fb4 != 0) {
        switch (grc->data.f308) {
        case 3:
        case 7:
        case 10:
            ATResp_CPIN(grc);
        }
    }
}
