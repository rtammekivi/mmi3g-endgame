/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
void RcssAddrBookSend_PassWdTime(struct GRemoteCtrl *grc, unsigned int *time) __asm__("FUN_08117bc0");

extern const char msg_abspwtParam[] __asm__("s_08305c80");
extern const char fmt_ceap[] __asm__("s_08305cb0");
extern const char msg_abspwtWrite[] __asm__("s_08305cc0");

void RcssAddrBookSend_PassWdTime(struct GRemoteCtrl *grc, unsigned int *time)
{
    char buf[52];

    if (time == 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abspwtParam);
    } else if (GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, fmt_ceap, *time)) != 0 && grc != 0)
        CDispatcher_SendError2Router(grc->owner->owner, msg_abspwtWrite);
}
