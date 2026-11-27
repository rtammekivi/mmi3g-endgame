/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
void ATResp_CTELCheck(struct GRemoteCtrl *grc) __asm__("FUN_0811b044");
extern const char str_mmi3g[] __asm__("s_08307c64");
extern const char str_chviOk[] __asm__("s_08307c6c");
extern const char str_creqhdi[] __asm__("s_08307c84");

int ATResp_CHVI(struct GRemoteCtrl *grc) __asm__("FUN_0811b154");

int ATResp_CHVI(struct GRemoteCtrl *grc)
{
    char buf[140];

    GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_chviOk, 200, str_mmi3g));
    ATResp_CTELCheck(grc);
    return GRemoteCtrl_ATSend(grc, str_creqhdi, 12);
}
