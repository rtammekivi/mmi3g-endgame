/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

void ATResp_CPMS(struct GRemoteCtrl *grc, const struct GRemoteCtrl_SmsStore *sms) __asm__("FUN_0811a7c0");

void ATResp_CPMSRead(struct GRemoteCtrl *grc) __asm__("FUN_0811a828");

void ATResp_CPMSRead(struct GRemoteCtrl *grc)
{
    ATResp_CPMS(grc, grc->data.sms);
}
