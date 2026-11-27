/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GRemoteCtrl_Write(struct GRemoteCtrl *grc, const void *data, unsigned int len, int dnl) __asm__("FUN_08107168");
void RcssAddrBookSend_Changed(struct GRemoteCtrl *grc, unsigned int *id, unsigned int reason) __asm__("FUN_08117d94");

extern const char msg_abschParam[] __asm__("s_08305f38");
extern const char fmt_cabv[] __asm__("s_08305f68");
extern const char msg_abschWrite[] __asm__("s_08305f7c");

void RcssAddrBookSend_Changed(struct GRemoteCtrl *grc, unsigned int *id, unsigned int reason)
{
    char buf[512];

    if (id == 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abschParam);
    } else if (grc->cfg.f80 != 0
               && GRemoteCtrl_Write(grc, buf, StarRec_PAL_sprintf(buf, fmt_cabv, *id, reason), 1) != 0 && grc != 0)
        CDispatcher_SendError2Router(grc->owner->owner, msg_abschWrite);
}
