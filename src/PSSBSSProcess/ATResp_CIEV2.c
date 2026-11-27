/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_ciev2[] __asm__("s_083073c8");

void ATResp_CIEV2(struct GRemoteCtrl *grc) __asm__("FUN_08119154");

void ATResp_CIEV2(struct GRemoteCtrl *grc)
{
    char buf[40];
    int n;

    if (grc->data.f308 == 3 && grc->data.f310 == 2) {
        n = StarRec_PAL_sprintf(buf, str_ciev2, grc->data.smsNew.index > 0);
        if (grc->cfg.fb0 != 0)
            GRemoteCtrl_ATSend(grc, buf, n);
    }
}
