/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamCount(void *args, unsigned int *count) __asm__("FUN_08158618");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int RcssAddrBookParse_CfgWnd(struct ATCtx *at, void *args) __asm__("FUN_08117c2c");

extern const char msg_abcwMode[] __asm__("s_08305cf4");
extern const char msg_abcwType[] __asm__("s_08305d38");
extern const char msg_abcwFilter[] __asm__("s_08305d7c");
extern const char msg_abcwSort[] __asm__("s_08305dc8");
extern const char msg_abcwWindowSize[] __asm__("s_08305e14");
extern const char msg_abcwPreSize[] __asm__("s_08305e5c");
extern const char msg_abcwSearchSize[] __asm__("s_08305eac");
extern const char msg_abcwCommand[] __asm__("s_08305efc");

int RcssAddrBookParse_CfgWnd(struct ATCtx *at, void *args)
{
    unsigned int cfg[7];
    unsigned int n;
    int ok = 1;
    struct GRemoteCtrl *grc = at != 0 ? at->grc : 0;
    int rc;

    if (grc == 0)
        return 1;
    AT_ParamCount(args, &n);
    if ((rc = AT_ParamInt(args, 0, &cfg[0])) != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abcwMode);
        ok = 0;
    } else if ((rc = AT_ParamInt(args, 1, &cfg[1])) != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abcwType);
        ok = 0;
    } else if ((rc = AT_ParamInt(args, 2, &cfg[2])) != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abcwFilter);
        ok = 0;
    } else if ((rc = AT_ParamInt(args, 3, &cfg[3])) != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abcwSort);
        ok = 0;
    } else if ((rc = AT_ParamInt(args, 4, &cfg[4])) != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abcwWindowSize);
        ok = 0;
    } else if (n <= 5) {
        if (GRemoteCtrl_SendCmd(grc, 75, cfg, 0) == 0) {
            if (grc != 0)
                CDispatcher_SendError2Router(grc->owner->owner, msg_abcwCommand);
            ok = 0;
        }
    } else if ((rc = AT_ParamInt(args, 5, &cfg[5])) != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abcwPreSize);
        ok = 0;
    } else if ((rc = AT_ParamInt(args, 6, &cfg[6])) != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abcwSearchSize);
        ok = 0;
    } else if (GRemoteCtrl_SendCmd(grc, 76, cfg, 0) == 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abcwCommand);
        ok = 0;
    }
    if (rc == 0 && (ok ^ 1))
        rc = 2;
    return AT_Result((struct ATCtx *)grc->link, rc);
}
