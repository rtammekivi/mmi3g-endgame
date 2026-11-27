/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_GetFd40(struct GRemoteCtrl *grc) __asm__("FUN_081077a0");
int GRemoteCtrl_AudioActive(struct GRemoteCtrl *grc) __asm__("FUN_0810778a");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int GRemote_onSendResp(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074d0");
int GRemoteCtrl_KeypadApply(struct GRemoteCtrl *grc) __asm__("FUN_08114a40");

int GRemoteCtrl_KeypadApply(struct GRemoteCtrl *grc)
{
    char buf[122];
    int on;
    int ok = 1;
    int fail = 1;
    int rc;

    if (grc == 0)
        return 0;
    if (GRemoteCtrl_GetFd40(grc) != 0 && grc->cfg.f64 != 0) {
        grc->cfg.f64 = 0;
        if (((grc->data.fd44 & 1) || (grc->data.fd44 & 32)) && GRemoteCtrl_AudioActive(grc) != 0
            && grc->data.handsFree == 1)
            rc = GRemoteCtrl_SendCmd(grc, 10, 0, 0);
        else if ((grc->data.fd44 & 1) || (grc->data.fd44 & 32)) {
            on = 1;
            rc = GRemoteCtrl_SendCmd(grc, 14, &on, 0);
        } else if (grc->data.fd44 & 16)
            rc = GRemoteCtrl_SendCmd(grc, 16, 0, 0);
        else {
            StarRec_PAL_memset(buf, 0, 122);
            rc = GRemoteCtrl_SendCmd(grc, 8, buf, 0);
        }
        if (rc == 0)
            ok = 0;
        else
            fail = 0;
        if (fail != 0) {
            if (ok == 0)
                GRemote_onSendResp(grc, 96, 0, 0);
            else
                GRemote_onSendResp(grc, 94, 0, 0);
        }
    }
    return ok;
}
