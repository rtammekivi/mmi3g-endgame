/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

#define RESP (*(const char *const *)0x083b0c38)

int ATResp_CMEETest(struct GRemoteCtrl *grc) __asm__("FUN_0811af7c");

int ATResp_CMEETest(struct GRemoteCtrl *grc)
{
    return GRemoteCtrl_ATSend(grc, RESP, StarRec_PAL_strlen(RESP));
}
