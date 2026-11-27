/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATLock {
    unsigned int status;
    unsigned int fac;
    unsigned int cls;
};

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_clckClass[] __asm__("s_08307aec");
extern const char str_clck[] __asm__("s_08307b00");

int ATResp_CLCK(struct GRemoteCtrl *grc, const struct ATLock *lck) __asm__("FUN_0811ab44");

int ATResp_CLCK(struct GRemoteCtrl *grc, const struct ATLock *lck)
{
    char buf[20];
    int n;

    if (lck->cls != 0)
        n = StarRec_PAL_sprintf(buf, str_clckClass, lck->status, lck->cls);
    else
        n = StarRec_PAL_sprintf(buf, str_clck, lck->status);
    return GRemoteCtrl_ATSend(grc, buf, n);
}
