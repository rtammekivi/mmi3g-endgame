/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssMsgIn {
    int type;
};

int RcssMsg_GetInteger(void *gcf, const char *key, int *out) __asm__("FUN_08107bd8");
int RcssMsgReceive_SetSmsSettings(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810cc80");

extern const char id_ssPeriode[] __asm__("s_082fc358");
extern const char id_ssReport[] __asm__("s_082fc3a0");
extern const char id_ssStore[] __asm__("s_082fc3e8");
extern const char msg_ssInvalid[] __asm__("s_082fc328");
extern const char msg_ssPeriode[] __asm__("s_082fc360");
extern const char msg_ssReport[] __asm__("s_082fc3a8");
extern const char msg_ssStore[] __asm__("s_082fc3f0");
extern const char msg_ssResp[] __asm__("s_082fc430");

int RcssMsgReceive_SetSmsSettings(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    int ok = 1;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_ssInvalid);
        ok = 0;
    } else {
        s->grc->data.smsSettings.valid = 0;
        if (RcssMsg_GetInteger(msg, id_ssPeriode, &s->grc->data.smsSettings.periode) != 0) {
            if (msg->type == 4) {
                CDispatcher_SendError2Router(s->owner, msg_ssPeriode);
                ok = 0;
            }
        } else if (RcssMsg_GetInteger(msg, id_ssReport, &s->grc->data.smsSettings.report) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_ssReport);
            ok = 0;
        } else if (RcssMsg_GetInteger(msg, id_ssStore, &s->grc->data.smsSettings.store) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_ssStore);
            ok = 0;
        } else {
            s->grc->data.smsSettings.valid = 1;
            if (GRemote_onSendResp(s->grc, 162, &s->grc->data.smsSettings, 0) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_ssResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
