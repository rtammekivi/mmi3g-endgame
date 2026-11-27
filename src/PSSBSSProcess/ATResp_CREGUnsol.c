/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetF9c(struct GRemoteCtrl *grc) __asm__("FUN_08107690");
void ATResp_CREG(struct GRemoteCtrl *grc, const char *mode) __asm__("FUN_08118ffc");
extern const char str_empty[] __asm__("d_083073a8");

void ATResp_CREGUnsol(struct GRemoteCtrl *grc) __asm__("FUN_0811903c");

void ATResp_CREGUnsol(struct GRemoteCtrl *grc)
{
    if (GRemoteCtrl_GetF9c(grc) != 0) {
        switch (grc->data.f308) {
        case 3:
        case 7:
        case 10:
            ATResp_CREG(grc, str_empty);
            break;
        }
    }
}
