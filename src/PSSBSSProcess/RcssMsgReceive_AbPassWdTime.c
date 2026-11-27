/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgReceive_AbPassWdTime(struct RcssSrv *s, void *msg) __asm__("FUN_0810cf5c");

extern const char id_abPassWdTimeKey[] __asm__("s_082fc708");
extern const char msg_abPassWdTimeInvalid[] __asm__("s_082fc6d8");
extern const char msg_abPassWdTimeGet[] __asm__("s_082fc710");
extern const char msg_abPassWdTimeResp[] __asm__("s_082fc758");

int RcssMsgReceive_AbPassWdTime(struct RcssSrv *s, void *msg)
{
    int *value = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_abPassWdTimeInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetInteger(msg, id_abPassWdTimeKey, &value) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_abPassWdTimeGet);
        }
        if (ok != 0) {
            if (GRemote_onSendResp(s->grc, 181, value, 0) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_abPassWdTimeResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
