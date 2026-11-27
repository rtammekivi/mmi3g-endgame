/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_creg[] __asm__("s_08307398");

void ATResp_CREG(struct GRemoteCtrl *grc, const char *mode) __asm__("FUN_08118ffc");

void ATResp_CREG(struct GRemoteCtrl *grc, const char *mode)
{
    char buf[20];

    GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_creg, mode, grc->data.f304));
}
