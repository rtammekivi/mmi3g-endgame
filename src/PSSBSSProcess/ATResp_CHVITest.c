/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_chvi[] __asm__("s_083078b0");

int ATResp_CHVITest(struct GRemoteCtrl *grc) __asm__("FUN_0811a300");

int ATResp_CHVITest(struct GRemoteCtrl *grc)
{
    char buf[40];

    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_chvi, 1, 6));
}
