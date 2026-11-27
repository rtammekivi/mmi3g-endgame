/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

struct AbSearchSpeller {
    unsigned int start;
    char chars[44];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int AT_ParamCount(void *args, unsigned int *count) __asm__("FUN_08158618");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
void AT_HexDecode(char *s) __asm__("FUN_08114c74");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int RcssAddrBookParse_SearchSpeller(struct ATCtx *at, void *args) __asm__("FUN_08118338");

extern const char msg_abssStart[] __asm__("s_083062e0");
extern const char msg_abssChar[] __asm__("s_0830632c");
extern const char msg_abssCommand[] __asm__("s_08306378");

int RcssAddrBookParse_SearchSpeller(struct ATCtx *at, void *args)
{
    char tmp[324];
    struct AbSearchSpeller req;
    unsigned int count;
    unsigned int len;
    int ok = 1;
    struct GRemoteCtrl *grc = at != 0 ? at->grc : 0;
    int rc;

    if (grc == 0)
        return 1;
    StarRec_PAL_memset(&req, 0, sizeof req);
    AT_ParamCount(args, &count);
    rc = AT_ParamInt(args, 0, &req.start);
    if (rc != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abssStart);
        ok = 0;
    } else {
        if (count > 1) {
            rc = AT_ParamString(args, 1, tmp, 321, &len);
            if (rc != 0) {
                if (grc != 0)
                    CDispatcher_SendError2Router(grc->owner->owner, msg_abssChar);
                ok = 0;
                goto out;
            }
            AT_HexDecode(tmp);
            StarRec_PAL_strncpy(req.chars, tmp, 41);
        }
        if (GRemoteCtrl_SendCmd(grc, 79, &req, 0) == 0) {
            if (grc != 0)
                CDispatcher_SendError2Router(grc->owner->owner, msg_abssCommand);
            ok = 0;
        }
    }
out:
    if (rc == 0 && (ok ^ 1))
        rc = 2;
    return AT_Result((struct ATCtx *)grc->link, rc);
}
