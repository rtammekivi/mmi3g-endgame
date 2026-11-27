/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgReceive_GetMissedCalls(struct RcssSrv *s, void *msg) __asm__("FUN_0810c768");

extern const char id_mcCount[] __asm__("s_082f75f4");
extern const char msg_mcInvalid[] __asm__("s_082fbd70");
extern const char msg_mcCount[] __asm__("s_082fbda4");
extern const char msg_mcResp[] __asm__("s_082fbdf8");

int RcssMsgReceive_GetMissedCalls(struct RcssSrv *s, void *msg)
{
    int *count = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_mcInvalid);
        ok = 0;
    } else if (GCFStruct_GetInteger(msg, id_mcCount, &count) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_mcCount);
        ok = 0;
    } else {
        s->grc->data.missedCalls = *count;
        if (GRemote_onSendResp(s->grc, 110, count, 0) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_mcResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
