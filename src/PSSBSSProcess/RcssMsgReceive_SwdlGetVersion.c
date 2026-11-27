/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int RcssMsgSend_SwdlVersion(struct RcssSrv *s, void *gcf, struct SwdlVersion *v) __asm__("FUN_08113610");
int RcssMsgReceive_SwdlGetVersion(struct RcssSrv *s, void *msg) __asm__("FUN_08113a28");

extern const char msg_sgvInvalid[] __asm__("s_08302b58");
extern const char msg_sgvResp[] __asm__("s_08302b88");
extern const char msg_sgvSend[] __asm__("s_08302bcc");

int RcssMsgReceive_SwdlGetVersion(struct RcssSrv *s, void *msg)
{
    void *resp = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sgvInvalid);
        ok = 0;
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_sgvResp);
        ok = 0;
    } else if (RcssMsgSend_SwdlVersion(s, resp, (struct SwdlVersion *)&s->grc->cfg.fcc) == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sgvSend);
        ok = 0;
    }
    return ok;
}
