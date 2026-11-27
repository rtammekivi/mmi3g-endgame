/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetF9c(struct GRemoteCtrl *grc) __asm__("FUN_08107690");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void ATResp_CREG(struct GRemoteCtrl *grc, const char *mode) __asm__("FUN_08118ffc");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char d_083073a8[] __asm__("d_083073a8");
extern const char str_ok[] __asm__("s_083073b0");

int ATResp_CREGRead(struct GRemoteCtrl *grc) __asm__("FUN_0811908c");

int ATResp_CREGRead(struct GRemoteCtrl *grc)
{
    char buf[12];

    StarRec_PAL_sprintf(buf, d_083073a8 + 4, GRemoteCtrl_GetF9c(grc) != 0);
    ATResp_CREG(grc, buf);
    return GRemoteCtrl_ATSend(grc, str_ok, 4);
}
