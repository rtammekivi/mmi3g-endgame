/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cmcc[] __asm__("s_08307a58");

int ATResp_CMCCRead(struct GRemoteCtrl *grc) __asm__("FUN_0811a908");

int ATResp_CMCCRead(struct GRemoteCtrl *grc)
{
    char buf[20];

    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cmcc, grc->data.missedCalls));
}
