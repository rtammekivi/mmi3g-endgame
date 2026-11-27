/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
extern const char str_cpmsNames[] __asm__("s_083079dc");

#define SMS_STORAGE_NAMES ((const char *const *)0x083b0c24)

void ATResp_CPMSNames(struct GRemoteCtrl *grc) __asm__("FUN_0811a760");

void ATResp_CPMSNames(struct GRemoteCtrl *grc)
{
    char buf[40];
    const char *const *names = SMS_STORAGE_NAMES;

    GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, str_cpmsNames, names[grc->data.sms[0].storage],
                                                     names[grc->data.sms[1].storage],
                                                     names[grc->data.sms[2].storage]));
}
