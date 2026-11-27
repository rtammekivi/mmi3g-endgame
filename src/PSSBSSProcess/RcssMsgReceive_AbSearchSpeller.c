/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgReceive_AbSearchSpeller(struct RcssSrv *s, void *msg) __asm__("FUN_0810dc14");

extern const char id_abssName[] __asm__("s_082fd8cc");
extern const char msg_abssInvalid[] __asm__("s_082fd898");
extern const char msg_abssName[] __asm__("s_082fd8dc");
extern const char msg_abssResp[] __asm__("s_082fd920");

int RcssMsgReceive_AbSearchSpeller(struct RcssSrv *s, void *msg)
{
    const char *name = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_abssInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetString(msg, id_abssName, &name) != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_abssName);
        if (GRemote_onSendResp(s->grc, 189, name, 0) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_abssResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
