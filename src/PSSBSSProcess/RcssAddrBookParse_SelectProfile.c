/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
void AT_HexDecode(char *s) __asm__("FUN_08114c74");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int RcssAddrBookParse_SelectProfile(struct ATCtx *at, void *args) __asm__("FUN_081178e8");

extern const char msg_abspId[] __asm__("s_08305ac0");
extern const char msg_abspPwd[] __asm__("s_08305b08");
extern const char msg_abspCommand[] __asm__("s_08305b54");

int RcssAddrBookParse_SelectProfile(struct ATCtx *at, void *args)
{
    char pwd[164];
    unsigned int id;
    unsigned int len;
    int ok = 1;
    struct GRemoteCtrl *grc = at != 0 ? at->grc : 0;
    int rc;

    if (grc == 0)
        return 1;
    rc = AT_ParamInt(args, 0, &id);
    if (rc != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abspId);
        ok = 0;
    } else if ((rc = AT_ParamString(args, 1, pwd, 161, &len)) != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abspPwd);
        ok = 0;
    } else {
        AT_HexDecode(pwd);
        if (GRemoteCtrl_SendCmd(grc, 73, pwd, id) == 0) {
            rc = 2;
            if (grc != 0)
                CDispatcher_SendError2Router(grc->owner->owner, msg_abspCommand);
            ok = 0;
        }
    }
    if (rc == 0 && (ok ^ 1))
        rc = 2;
    return AT_Result((struct ATCtx *)grc->link, rc);
}
