/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
int GRemoteCtrl_TimerStart(struct GRemoteCtrl *grc, unsigned int idx) __asm__("FUN_0811b580");
extern const char str_cboot[] __asm__("s_08307d14");

void ATResp_CBOOT(struct GRemoteCtrl *grc) __asm__("FUN_0811b658");

void ATResp_CBOOT(struct GRemoteCtrl *grc)
{
    if (grc->cfg.f7c != 0)
        GRemoteCtrl_ATSend(grc, str_cboot, 10);
    GRemoteCtrl_TimerStart(grc, 2);
}
