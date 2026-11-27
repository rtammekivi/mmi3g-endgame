/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cmgo[] __asm__("s_08307a30");
extern const unsigned int sms_storages[] __asm__("d_08307ec0");

int ATResp_CMGORead(struct GRemoteCtrl *grc) __asm__("FUN_0811a848");

int ATResp_CMGORead(struct GRemoteCtrl *grc)
{
    char buf[32];
    int on = grc->cfg.fa8 != 0;
    unsigned int st;

    if (grc->data.f8e98 == 0xff)
        st = 0;
    else
        st = grc->data.f8e98;
    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cmgo, on, sms_storages[st]));
}
