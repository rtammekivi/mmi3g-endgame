/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_resp[] __asm__("s_083075bc");

int ATResp_CLCKTest(struct GRemoteCtrl *grc) __asm__("FUN_081197ec");

int ATResp_CLCKTest(struct GRemoteCtrl *grc)
{
    return GRemoteCtrl_ATSend(grc, str_resp, StarRec_PAL_strlen(str_resp));
}
