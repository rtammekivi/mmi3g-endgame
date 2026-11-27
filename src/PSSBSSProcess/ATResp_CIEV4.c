/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_ciev4[] __asm__("s_08307d20");

void ATResp_CIEV4(struct GRemoteCtrl *grc) __asm__("FUN_0811b690");

void ATResp_CIEV4(struct GRemoteCtrl *grc)
{
    unsigned int n = StarRec_PAL_strlen(str_ciev4);

    if (grc->cfg.fb0 != 0)
        GRemoteCtrl_ATSend(grc, str_ciev4, n);
}
