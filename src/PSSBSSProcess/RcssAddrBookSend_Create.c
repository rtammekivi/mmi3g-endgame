/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_ATSend(struct GRemoteCtrl *grc, const char *s, unsigned int len) __asm__("FUN_0810713c");
void RcssAddrBookSend_Create(struct GRemoteCtrl *grc, unsigned int *id) __asm__("FUN_08118a6c");

extern const char msg_abscParam[] __asm__("s_08306840");
extern const char fmt_cabc[] __asm__("s_0830686c");
extern const char msg_abscWrite[] __asm__("s_0830687c");

void RcssAddrBookSend_Create(struct GRemoteCtrl *grc, unsigned int *id)
{
    char buf[200];

    if (id == 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abscParam);
    } else if (GRemoteCtrl_ATSend(grc, buf, StarRec_PAL_sprintf(buf, fmt_cabc, *id)) != 0 && grc != 0)
        CDispatcher_SendError2Router(grc->owner->owner, msg_abscWrite);
}
