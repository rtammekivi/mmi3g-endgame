/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
void RcssAddrBookSend_Speller(struct GRemoteCtrl *grc, const char *chars) __asm__("FUN_08118464");

extern const char msg_absspParam[] __asm__("s_083063bc");
extern const char fmt_cass[] __asm__("s_083063ec");
extern const char msg_absspWrite[] __asm__("s_083063fc");

void RcssAddrBookSend_Speller(struct GRemoteCtrl *grc, const char *chars)
{
    char buf[512];
    char hex[164];

    if (chars == 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_absspParam);
        return;
    }
    AT_HexEncode(hex, chars);
    if (GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, fmt_cass, hex)) != 0 && grc != 0)
        CDispatcher_SendError2Router(grc->owner->owner, msg_absspWrite);
}
