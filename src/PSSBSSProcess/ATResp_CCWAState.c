/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_ccwa[] __asm__("s_08307b4c");

int ATResp_CCWAState(struct GRemoteCtrl *grc, const unsigned int *cw) __asm__("FUN_0811ac44");

int ATResp_CCWAState(struct GRemoteCtrl *grc, const unsigned int *cw)
{
    char buf[20];

    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_ccwa, cw[0], cw[1]));
}
