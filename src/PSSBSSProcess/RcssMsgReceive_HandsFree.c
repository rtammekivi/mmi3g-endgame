/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int RcssMsgSend_GetCallList(struct RcssSrv *s, void *arg) __asm__("FUN_0810e478");
int RcssMsgReceive_HandsFree(struct RcssSrv *s, void *msg) __asm__("FUN_0810e530");

extern const char msg_hfInvalid[] __asm__("s_082fe40c");
extern const char id_hfMode[] __asm__("s_082f74f8");
extern const char msg_hfMode[] __asm__("s_082fe43c");
extern const char str_hfOff[] __asm__("s_082f4bc8");
extern const char str_hfOn[] __asm__("s_082f4bb8");
extern const char msg_hfWrongMode[] __asm__("s_082fe48c");

int RcssMsgReceive_HandsFree(struct RcssSrv *s, void *msg)
{
    const char *mode = 0;
    int ok = 1;
    int off = 0;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_hfInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_hfMode, &mode) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_hfMode);
            ok = 0;
        } else if (StarRec_PAL_strcmp(str_hfOff, mode) == 0)
            off = 1;
        else if (StarRec_PAL_strcmp(str_hfOn, mode) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_hfWrongMode);
            ok = 0;
        }
        if (ok == 0)
            return 0;
        if (s->grc->data.handsFree != off) {
            s->grc->data.handsFree = off;
            RcssMsgSend_GetCallList(s, 0);
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
