/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int RcssMsgReceive_IMSI(struct RcssSrv *s, void *msg) __asm__("FUN_0810ab64");

extern const char id_imsi[] __asm__("s_082f96fc");
extern const char msg_imsiInvalid[] __asm__("s_082f96d4");
extern const char msg_imsiGet[] __asm__("s_082f9704");
extern const char msg_imsiResp[] __asm__("s_082f9750");

int RcssMsgReceive_IMSI(struct RcssSrv *s, void *msg)
{
    const char *v = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_imsiInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetString(msg, id_imsi, &v) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_imsiGet);
        }
        if (ok == 0)
            return 0;
        StarRec_PAL_strncpy(s->grc->data.simId, v, 39);
        if (GRemote_onSendResp(s->grc, 106, 0, 0) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_imsiResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
