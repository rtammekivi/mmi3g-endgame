/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
int GRemoteCtrl_TimerStart(struct GRemoteCtrl *grc, unsigned int idx) __asm__("FUN_0811b580");
extern const char str_ring[] __asm__("s_08307818");

void ATResp_RING(struct GRemoteCtrl *grc) __asm__("FUN_0811b5c0");

void ATResp_RING(struct GRemoteCtrl *grc)
{
    if (grc->data.fd44 & 16)
        GRemoteCtrl_ATSend(grc, str_ring, 8);
    GRemoteCtrl_TimerStart(grc, 1);
}
