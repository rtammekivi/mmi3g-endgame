/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int RcssMsgReceive_LocateHandset(struct RcssSrv *s, void *msg) __asm__("FUN_0810ded0");

extern const char id_lhLocate[] __asm__("s_082fdcc4");
extern const char str_lhOn[] __asm__("s_082fdd14");
extern const char msg_lhInvalid[] __asm__("s_082fdc90");
extern const char msg_lhLocate[] __asm__("s_082fdccc");
extern const char msg_lhResp[] __asm__("s_082fdd28");

int RcssMsgReceive_LocateHandset(struct RcssSrv *s, void *msg)
{
    const char *locate = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_lhInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_lhLocate, &locate) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_lhLocate);
        } else if (StarRec_PAL_strcmp(str_lhOn, locate) == 0)
            s->grc->data.locateHandset = 1;
        else
            s->grc->data.locateHandset = 0;
        if (GRemote_onSendResp(s->grc, 192, &s->grc->data.locateHandset, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_lhResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
