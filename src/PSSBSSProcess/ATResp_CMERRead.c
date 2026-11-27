/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
extern const char str_cmer[] __asm__("s_08307c10");

int ATResp_CMERRead(struct GRemoteCtrl *grc) __asm__("FUN_0811af2c");

int ATResp_CMERRead(struct GRemoteCtrl *grc)
{
    char buf[12];

    StarRec_PAL_sprintf(buf, str_cmer, (grc->cfg.fb0 != 0) * 2);
    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_strlen(buf));
}
