/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetFd54(struct GRemoteCtrl *grc) __asm__("FUN_081076e6");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cmut[] __asm__("s_0830761c");

int ATResp_CMUTRead(struct GRemoteCtrl *grc) __asm__("FUN_08119854");

int ATResp_CMUTRead(struct GRemoteCtrl *grc)
{
    char buf[20];

    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cmut, GRemoteCtrl_GetFd54(grc) == 1));
}
