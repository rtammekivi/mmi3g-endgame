/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
const char *GRemoteCtrl_CurName(struct GRemoteCtrl *grc) __asm__("FUN_081075d8");
void AT_SendError(struct GRemoteCtrl *grc, unsigned int code) __asm__("FUN_081193e4");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cpbs[] __asm__("s_08307654");

void ATResp_CPBSRead(struct GRemoteCtrl *grc) __asm__("FUN_08119a40");

void ATResp_CPBSRead(struct GRemoteCtrl *grc)
{
    char buf[40];
    int used = GRemoteCtrl_Elem(grc, grc->cfg.f5c)->used;
    int total;

    if (used < 0)
        used = 0;
    total = GRemoteCtrl_Elem(grc, grc->cfg.f5c)->total;
    if (total == 0)
        AT_SendError(grc, 0x100);
    else
        GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cpbs, GRemoteCtrl_CurName(grc), used, total));
}
