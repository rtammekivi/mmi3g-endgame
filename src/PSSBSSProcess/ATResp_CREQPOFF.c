/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_creqpoff[] __asm__("s_08307bbc");

int ATResp_CREQPOFF(struct GRemoteCtrl *grc) __asm__("FUN_0811ae6c");

int ATResp_CREQPOFF(struct GRemoteCtrl *grc)
{
    return GRemoteCtrl_ATSend(grc, str_creqpoff, 16);
}
