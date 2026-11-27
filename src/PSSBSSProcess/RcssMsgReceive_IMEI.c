/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int RcssMsgReceive_IMEI(struct RcssSrv *s, void *msg) __asm__("FUN_0810ac18");

extern const char id_imei[] __asm__("s_082f97c4");
extern const char msg_imeiInvalid[] __asm__("s_082f979c");
extern const char msg_imeiGet[] __asm__("s_082f97cc");
extern const char msg_imeiResp[] __asm__("s_082f9808");

int RcssMsgReceive_IMEI(struct RcssSrv *s, void *msg)
{
    const char *v = 0;
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_imeiInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetString(msg, id_imei, &v) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_imeiGet);
        }
        if (ok == 0)
            return 0;
        StarRec_PAL_strncpy(s->grc->data.imei, v, 49);
        if (GRemote_onSendResp(s->grc, 107, 0, 0) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_imeiResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
