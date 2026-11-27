/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATLock {
    unsigned int status;
    unsigned int fac;
    unsigned int cls;
};

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_clck[] __asm__("s_08307ad4");
extern const char *const lock_facilities[] __asm__("d_083b06ac");

int ATResp_CLCKState(struct GRemoteCtrl *grc, const struct ATLock *lck) __asm__("FUN_0811aaf4");

int ATResp_CLCKState(struct GRemoteCtrl *grc, const struct ATLock *lck)
{
    char buf[32];

    return GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_clck, lock_facilities[lck->fac],
                                                           lck->status, lck->cls));
}
