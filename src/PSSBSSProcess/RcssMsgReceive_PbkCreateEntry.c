/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int GetPhonebookEntryFromGCF(struct GRemoteCtrl_Elem **out, struct RcssSrv *s, void *msg, int mode)
    __asm__("FUN_0810bb38");
int RcssMsgReceive_PbkCreateEntry(struct RcssSrv *s, void *msg) __asm__("FUN_0810c558");

extern const char msg_pbkCreateGet[] __asm__("s_082fbafc");
extern const char msg_pbkCreateResp[] __asm__("s_082fbb40");

int RcssMsgReceive_PbkCreateEntry(struct RcssSrv *s, void *msg)
{
    int ok = 1;
    struct GRemoteCtrl_Elem *e;

    if (s == 0)
        ok = 0;
    else {
        e = 0;
        if (GetPhonebookEntryFromGCF(&e, s, msg, 1) != 3) {
            CDispatcher_SendError2Router(s->owner, msg_pbkCreateGet);
            ok = 0;
        } else if (e != 0) {
            if (GRemote_onSendResp(s->grc, 129, e, 0) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_pbkCreateResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
