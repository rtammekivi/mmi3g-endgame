/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_chdi[] __asm__("s_083078c8");

int ATResp_CHDITest(struct GRemoteCtrl *grc) __asm__("FUN_0811a33c");

int ATResp_CHDITest(struct GRemoteCtrl *grc)
{
    char buf[40];

    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_chdi, 0, 6));
}
