/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

struct AbDelete {
    unsigned int entryId;
    unsigned int hash;
};

int AT_ParamCount(void *args, unsigned int *count) __asm__("FUN_08158618");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int RcssAddrBookParse_Delete(struct ATCtx *at, void *args) __asm__("FUN_08118e44");

extern const char msg_abdEntryId[] __asm__("s_08306b88");
extern const char msg_abdHash[] __asm__("s_08306bcc");
extern const char msg_abdCommand[] __asm__("s_08306c0c");

int RcssAddrBookParse_Delete(struct ATCtx *at, void *args)
{
    unsigned int count;
    struct AbDelete req;
    int ok = 1;
    struct GRemoteCtrl *grc = at != 0 ? at->grc : 0;
    int rc;

    if (grc == 0)
        return 1;
    AT_ParamCount(args, &count);
    rc = AT_ParamInt(args, 0, &req.entryId);
    if (rc != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abdEntryId);
        ok = 0;
    } else {
        req.hash = 0;
        if (count > 1 && (rc = AT_ParamInt(args, 1, &req.hash)) != 0) {
            if (grc != 0)
                CDispatcher_SendError2Router(grc->owner->owner, msg_abdHash);
            ok = 0;
        } else if (GRemoteCtrl_SendCmd(grc, 83, &req, 0) == 0) {
            if (grc != 0)
                CDispatcher_SendError2Router(grc->owner->owner, msg_abdCommand);
            ok = 0;
        }
    }
    if (rc == 0 && (ok ^ 1))
        rc = 2;
    return AT_Result((struct ATCtx *)grc->link, rc);
}
