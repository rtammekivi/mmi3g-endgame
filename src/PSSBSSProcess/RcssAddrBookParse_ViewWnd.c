/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int RcssAddrBookParse_ViewWnd(struct ATCtx *at, void *args) __asm__("FUN_08117e14");

extern const char msg_abvwEntryId[] __asm__("s_08305fb0");
extern const char msg_abvwMovement[] __asm__("s_08305ff8");
extern const char msg_abvwCommand[] __asm__("s_08306040");

int RcssAddrBookParse_ViewWnd(struct ATCtx *at, void *args)
{
    unsigned int view[2];
    int ok = 1;
    struct GRemoteCtrl *grc = at != 0 ? at->grc : 0;
    int rc;

    if (grc == 0)
        return 1;
    if ((rc = AT_ParamInt(args, 0, &view[0])) != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abvwEntryId);
        ok = 0;
    } else if ((rc = AT_ParamInt(args, 1, &view[1])) != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abvwMovement);
        ok = 0;
    } else if (GRemoteCtrl_SendCmd(grc, 77, view, 0) == 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abvwCommand);
        ok = 0;
    }
    if (rc == 0 && (ok ^ 1))
        rc = 2;
    return AT_Result((struct ATCtx *)grc->link, rc);
}
