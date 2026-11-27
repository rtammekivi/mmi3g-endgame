/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cmss[] __asm__("s_08307aa8");

int ATResp_CMSS(struct GRemoteCtrl *grc, const unsigned int *index) __asm__("FUN_0811aa20");

int ATResp_CMSS(struct GRemoteCtrl *grc, const unsigned int *index)
{
    char buf[32];

    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cmss, *index));
}
