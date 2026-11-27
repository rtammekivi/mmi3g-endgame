/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_ccwaTest[] __asm__("s_08307570");

int ATResp_CCWATest(struct GRemoteCtrl *grc) __asm__("FUN_08119750");

int ATResp_CCWATest(struct GRemoteCtrl *grc)
{
    return GRemoteCtrl_ATSend(grc, str_ccwaTest, StarRec_PAL_strlen(str_ccwaTest));
}
