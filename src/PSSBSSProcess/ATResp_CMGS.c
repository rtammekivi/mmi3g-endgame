/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cmgs[] __asm__("s_08307a9c");

int ATResp_CMGS(struct GRemoteCtrl *grc, const unsigned int *index) __asm__("FUN_0811a9e4");

int ATResp_CMGS(struct GRemoteCtrl *grc, const unsigned int *index)
{
    char buf[32];

    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cmgs, *index));
}
