/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgReceive_SmsWrite(struct RcssSrv *s, void *msg) __asm__("FUN_0810cec0");

extern const char id_smsWriteKey[] __asm__("s_082fadb0");
extern const char msg_smsWriteInvalid[] __asm__("s_082fc624");
extern const char msg_smsWriteGet[] __asm__("s_082fc64c");
extern const char msg_smsWriteResp[] __asm__("s_082fc688");

int RcssMsgReceive_SmsWrite(struct RcssSrv *s, void *msg)
{
    int *value = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsWriteInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetInteger(msg, id_smsWriteKey, &value) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_smsWriteGet);
        }
        if (ok != 0) {
            if (GRemote_onSendResp(s->grc, 179, value, 0) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_smsWriteResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
