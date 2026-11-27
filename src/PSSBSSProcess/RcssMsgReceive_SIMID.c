/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int RcssMsgReceive_SIMID(struct RcssSrv *s, void *msg) __asm__("FUN_0810aab0");

extern const char id_simId[] __asm__("s_082f9630");
extern const char msg_simIdInvalid[] __asm__("s_082f9604");
extern const char msg_simIdGet[] __asm__("s_082f9638");
extern const char msg_simIdResp[] __asm__("s_082f9688");

int RcssMsgReceive_SIMID(struct RcssSrv *s, void *msg)
{
    const char *v = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_simIdInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetString(msg, id_simId, &v) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_simIdGet);
        }
        if (ok == 0)
            return 0;
        StarRec_PAL_strncpy(s->grc->data.simId, v, 39);
        if (GRemote_onSendResp(s->grc, 105, 0, 0) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_simIdResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
