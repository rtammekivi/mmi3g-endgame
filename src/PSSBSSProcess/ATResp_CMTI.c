/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
void ATResp_CIEV2(struct GRemoteCtrl *grc) __asm__("FUN_08119154");
extern const char str_cmti[] __asm__("s_08307ac0");
extern const char *const sms_storageNames[] __asm__("d_083b0c24");

int ATResp_CMTI(struct GRemoteCtrl *grc, const struct GRemoteCtrl_SmsNew *sms) __asm__("FUN_0811aa98");

int ATResp_CMTI(struct GRemoteCtrl *grc, const struct GRemoteCtrl_SmsNew *sms)
{
    char buf[32];

    ATResp_CIEV2(grc);
    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cmti, sms_storageNames[sms->storage],
                                                           sms->index));
}
