/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetFa0(struct GRemoteCtrl *grc) __asm__("FUN_081077cc");
int ATResp_CLCC(struct GRemoteCtrl *grc) __asm__("FUN_0811b1b4");

int ATResp_CLCCUnsol(struct GRemoteCtrl *grc) __asm__("FUN_0811b360");

int ATResp_CLCCUnsol(struct GRemoteCtrl *grc)
{
    switch (grc->data.f308) {
    case 3:
    case 7:
    case 8:
    case 9:
    case 10:
        if (GRemoteCtrl_GetFa0(grc) != 0)
            ATResp_CLCC(grc);
        break;
    }
}
