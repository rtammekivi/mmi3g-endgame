/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCallFwd {
    unsigned int status;
    unsigned int reason;
    unsigned int cls;
    char number[164];
    unsigned int type;
    unsigned int time;
};

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_ccfc[] __asm__("s_08307b0c");

int ATResp_CCFCState(struct GRemoteCtrl *grc, const struct ATCallFwd *cf) __asm__("FUN_0811ab98");

int ATResp_CCFCState(struct GRemoteCtrl *grc, const struct ATCallFwd *cf)
{
    char buf[80];

    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_ccfc, cf->reason, cf->status, cf->number,
                                                           cf->type, cf->cls, cf->time));
}
