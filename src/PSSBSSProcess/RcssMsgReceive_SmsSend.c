/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgReceive_SmsSend(struct RcssSrv *s, void *msg) __asm__("FUN_0810cd88");

extern const char id_smsSendKey[] __asm__("s_082fc4b0");
extern const char msg_smsSendInvalid[] __asm__("s_082fc484");
extern const char msg_smsSendGet[] __asm__("s_082fc4b8");
extern const char msg_smsSendResp[] __asm__("s_082fc500");

int RcssMsgReceive_SmsSend(struct RcssSrv *s, void *msg)
{
    int *value = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsSendInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetInteger(msg, id_smsSendKey, &value) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_smsSendGet);
        }
        if (ok != 0) {
            if (GRemote_onSendResp(s->grc, 177, value, 0) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_smsSendResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
