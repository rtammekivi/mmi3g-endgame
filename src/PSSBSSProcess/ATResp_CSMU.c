/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
void ATResp_CSMS(struct GRemoteCtrl *grc, const struct GRemoteCtrl_SmsSettings *set) __asm__("FUN_0811ada8");
extern const char str_csmu[] __asm__("s_08307bac");

void ATResp_CSMU(struct GRemoteCtrl *grc, const int *changed) __asm__("FUN_0811ae00");

void ATResp_CSMU(struct GRemoteCtrl *grc, const int *changed)
{
    if (grc->cfg.f80 != 0) {
        if (grc->cfg.fcc < 200 || changed == 0 || *changed == 0) {
            GRemoteCtrl_ATSend(grc, str_csmu, 12);
            ATResp_CSMS(grc, &grc->data.smsSettings);
        }
    }
}
