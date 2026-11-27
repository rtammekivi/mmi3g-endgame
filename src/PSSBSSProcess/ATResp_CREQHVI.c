/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_mmi3g[] __asm__("s_08307c64");
extern const char str_creqhviNone[] __asm__("s_08307d50");
extern const char str_creqhvi[] __asm__("s_08307d6c");

void ATResp_CREQHVI(struct GRemoteCtrl *grc, const char *ver) __asm__("FUN_0811b764");

void ATResp_CREQHVI(struct GRemoteCtrl *grc, const char *ver)
{
    char buf[40];
    int n;

    if (ver == 0)
        n = StarRec_PAL_sprintf(buf, str_creqhviNone, str_mmi3g);
    else
        n = StarRec_PAL_sprintf(buf, str_creqhvi, ver, str_mmi3g);
    GRemoteCtrl_ATSend(grc, buf, n);
}
