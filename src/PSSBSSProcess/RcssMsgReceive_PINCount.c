/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgReceive_PINCount(struct RcssSrv *s, void *msg) __asm__("FUN_0810accc");

extern const char id_pinCount[] __asm__("s_082f9880");
extern const char msg_pinInvalid[] __asm__("s_082f9854");
extern const char msg_pinGet[] __asm__("s_082f988c");
extern const char msg_pinResp[] __asm__("s_082f98d0");

int RcssMsgReceive_PINCount(struct RcssSrv *s, void *msg)
{
    int *count = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_pinInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetInteger(msg, id_pinCount, &count) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_pinGet);
        }
        if (ok == 0)
            return 0;
        s->grc->data.fd8c = *count;
        if (GRemote_onSendResp(s->grc, 0x90, 0, 0) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_pinResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
