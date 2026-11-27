/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgReceive_Language(struct RcssSrv *s, void *msg) __asm__("FUN_0810e388");

extern const char id_langLanguage[] __asm__("s_082fe2f8");
extern const char msg_langInvalid[] __asm__("s_082fe2cc");
extern const char msg_langGet[] __asm__("s_082fe304");
extern const char msg_langResp[] __asm__("s_082fe344");

int RcssMsgReceive_Language(struct RcssSrv *s, void *msg)
{
    const char *language = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_langInvalid);
        ok = 0;
    } else if (GCFStruct_GetString(msg, id_langLanguage, &language) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_langGet);
        ok = 0;
    } else if (GRemote_onSendResp(s->grc, 120, language, 0) == 0) {
        CDispatcher_SendError2Router(s->owner, msg_langResp);
        ok = 0;
    }
    if (ok != 0)
        return 3;
    return 0;
}
