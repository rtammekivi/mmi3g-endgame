/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssSmsc {
    int type;
    char number[84];
};

char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int RcssMsgReceive_GetSMSC(struct RcssSrv *s, void *msg) __asm__("FUN_0810cba0");

extern const char id_smscNumber[] __asm__("s_082fae50");
extern const char id_smscType[] __asm__("s_082fc294");
extern const char msg_smscInvalid[] __asm__("s_082fc224");
extern const char msg_smscNumber[] __asm__("s_082fc250");
extern const char msg_smscType[] __asm__("s_082fc29c");
extern const char msg_smscResp[] __asm__("s_082fc2e0");

int RcssMsgReceive_GetSMSC(struct RcssSrv *s, void *msg)
{
    struct RcssSmsc smsc;
    int ok = 1;
    const char *number = 0;
    int *type = 0;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smscInvalid);
        ok = 0;
    } else if (GCFStruct_GetString(msg, id_smscNumber, &number) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_smscNumber);
        ok = 0;
    } else if (GCFStruct_GetInteger(msg, id_smscType, &type) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_smscType);
        ok = 0;
    } else {
        StarRec_PAL_strcpy(smsc.number, number);
        smsc.type = *type;
        if (GRemote_onSendResp(s->grc, 161, &smsc, 0) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_smscResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
