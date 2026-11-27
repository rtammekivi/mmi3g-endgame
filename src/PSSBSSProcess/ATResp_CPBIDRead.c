/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int ATResp_CPBIDList(struct GRemoteCtrl *grc) __asm__("FUN_08119de4");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
void AT_SendError(struct GRemoteCtrl *grc, unsigned int code) __asm__("FUN_081193e4");
extern const char str_ok[] __asm__("s_083073b0");

void ATResp_CPBIDRead(struct GRemoteCtrl *grc) __asm__("FUN_08119ec0");

void ATResp_CPBIDRead(struct GRemoteCtrl *grc)
{
    if (ATResp_CPBIDList(grc) == 1)
        GRemoteCtrl_ATSend(grc, str_ok, 4);
    else
        AT_SendError(grc, 4);
}
