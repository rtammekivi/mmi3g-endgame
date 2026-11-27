/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgReceive_SmsSendStored(struct RcssSrv *s, void *msg) __asm__("FUN_0810ce24");

extern const char id_smsSendStoredKey[] __asm__("s_082fc4b0");
extern const char msg_smsSendStoredInvalid[] __asm__("s_082fc54c");
extern const char msg_smsSendStoredGet[] __asm__("s_082fc580");
extern const char msg_smsSendStoredResp[] __asm__("s_082fc5cc");

int RcssMsgReceive_SmsSendStored(struct RcssSrv *s, void *msg)
{
    int *value = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsSendStoredInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetInteger(msg, id_smsSendStoredKey, &value) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_smsSendStoredGet);
        }
        if (ok != 0) {
            if (GRemote_onSendResp(s->grc, 178, value, 0) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_smsSendStoredResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
