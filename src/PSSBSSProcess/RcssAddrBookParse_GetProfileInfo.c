/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int RcssAddrBookParse_GetProfileInfo(struct ATCtx *at, void *args) __asm__("FUN_081179d0");

extern const char msg_abgpiCommand[] __asm__("s_08305b98");

int RcssAddrBookParse_GetProfileInfo(struct ATCtx *at, void *args)
{
    int rc = 0;
    int ok = 1;
    struct GRemoteCtrl *grc = at != 0 ? at->grc : 0;

    if (grc == 0)
        return 1;
    if (GRemoteCtrl_SendCmd(grc, 74, 0, 0) == 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abgpiCommand);
        ok = 0;
    }
    if (rc == 0 && (ok ^ 1))
        rc = 2;
    return AT_Result((struct ATCtx *)grc->link, rc);
}
