/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsg_GetInteger(void *gcf, const char *key, int *out) __asm__("FUN_08107bd8");
int RcssMsgReceive_AbCreate(struct RcssSrv *s, void *msg) __asm__("FUN_0810de38");

extern const char id_abEntryId[] __asm__("s_082faef4");
extern const char msg_abcrInvalid[] __asm__("s_082fdbdc");
extern const char msg_abcrEntryId[] __asm__("s_082fdc08");
extern const char msg_abcrResp[] __asm__("s_082fdc44");

int RcssMsgReceive_AbCreate(struct RcssSrv *s, void *msg)
{
    int entryId;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_abcrInvalid);
        ok = 0;
    } else {
        if (RcssMsg_GetInteger(msg, id_abEntryId, &entryId) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_abcrEntryId);
        }
        if (ok != 0) {
            if (GRemote_onSendResp(s->grc, 188, &entryId, 0) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_abcrResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
