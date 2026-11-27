/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

void ATResp_CTEL(struct GRemoteCtrl *grc) __asm__("FUN_081198c0");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_ok[] __asm__("s_083073b0");

int ATResp_CTELRead(struct GRemoteCtrl *grc) __asm__("FUN_08119954");

int ATResp_CTELRead(struct GRemoteCtrl *grc)
{
    ATResp_CTEL(grc);
    return GRemoteCtrl_ATSend(grc, str_ok, 4);
}
