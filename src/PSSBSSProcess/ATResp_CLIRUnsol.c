/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_clirUnsol[] __asm__("s_0830755c");

void ATResp_CLIRUnsol(struct GRemoteCtrl *grc, const unsigned int *v) __asm__("FUN_08119714");

void ATResp_CLIRUnsol(struct GRemoteCtrl *grc, const unsigned int *v)
{
    char buf[32];

    GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_clirUnsol, v[1], v[0]));
}
