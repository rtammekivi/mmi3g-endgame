/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cnmi[] __asm__("s_08307a7c");

int ATResp_CNMIRead(struct GRemoteCtrl *grc) __asm__("FUN_0811a994");

int ATResp_CNMIRead(struct GRemoteCtrl *grc)
{
    char buf[40];

    const int *c = &grc->cfg.f68;

    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cnmi, c[0], c[1], c[2], c[3], c[4]));
}
