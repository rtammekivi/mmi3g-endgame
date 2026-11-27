/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgReceive_AbChanged(struct RcssSrv *s, void *msg) __asm__("FUN_0810d510");

extern const char id_abcProfileId[] __asm__("s_082fd0b4");
extern const char id_abcFlag[] __asm__("s_082fd0fc");
extern const char msg_abcInvalid[] __asm__("s_082fd088");
extern const char msg_abcProfileId[] __asm__("s_082fd0c0");
extern const char msg_abcFlag[] __asm__("s_082fd104");
extern const char msg_abcResp[] __asm__("s_082fd144");

int RcssMsgReceive_AbChanged(struct RcssSrv *s, void *msg)
{
    int *profileId = 0;
    int *flag = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_abcInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetInteger(msg, id_abcProfileId, &profileId) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_abcProfileId);
            ok = 0;
        } else if (GCFStruct_GetInteger(msg, id_abcFlag, &flag) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_abcFlag);
            ok = 0;
        }
        if (ok != 0) {
            if (GRemote_onSendResp(s->grc, 183, profileId, *flag) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_abcResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
