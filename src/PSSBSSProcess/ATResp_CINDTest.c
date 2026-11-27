/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
extern char d_083a0907[] __asm__("d_083a0907");

int ATResp_CINDTest(struct GRemoteCtrl *grc) __asm__("FUN_0811921c");

int ATResp_CINDTest(struct GRemoteCtrl *grc)
{
    const char **resp = (const char **)(d_083a0907 + 0x10329);

    return GRemoteCtrl_ATSend(grc, *resp, StarRec_PAL_strlen(*resp));
}
