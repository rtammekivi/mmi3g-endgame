/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cpbr[] __asm__("s_08307668");

int ATResp_CPBRTest(struct GRemoteCtrl *grc) __asm__("FUN_08119acc");

int ATResp_CPBRTest(struct GRemoteCtrl *grc)
{
    char buf[40];
    int used = GRemoteCtrl_Elem(grc, grc->cfg.f5c)->used;

    if (used < 0)
        used = 0;
    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cpbr, 1, used, 40, 50));
}
