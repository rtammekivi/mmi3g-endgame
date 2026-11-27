/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cmgo[] __asm__("s_08307a48");
extern const unsigned int sms_storages[] __asm__("d_08307ec0");

void ATResp_CMGO(struct GRemoteCtrl *grc, const unsigned int *st) __asm__("FUN_0811a8ac");

void ATResp_CMGO(struct GRemoteCtrl *grc, const unsigned int *st)
{
    char buf[32];
    unsigned int i;

    if (st == 0 || *st == 0xff)
        i = 0;
    else
        i = *st;
    if (grc->cfg.fa8 != 0)
        GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cmgo, sms_storages[i]));
}
