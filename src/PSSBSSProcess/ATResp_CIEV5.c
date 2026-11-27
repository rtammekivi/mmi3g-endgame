/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_ciev[] __asm__("s_08307b88");

void ATResp_CIEV5(struct GRemoteCtrl *grc) __asm__("FUN_0811ad60");

void ATResp_CIEV5(struct GRemoteCtrl *grc)
{
    char buf[20];
    int n;

    n = StarRec_PAL_sprintf(buf, str_ciev, grc->data.fd8c);
    if (grc->cfg.fb0 != 0)
        GRemoteCtrl_ATSend(grc, buf, n);
}
