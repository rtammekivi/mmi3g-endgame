/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
int RcssMsg_GetInteger(void *gcf, const char *key, int *out) __asm__("FUN_08107bd8");
int RcssMsgReceive_SMSReceived(struct RcssSrv *s, void *msg) __asm__("FUN_0810ca30");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const char id_srIndex[] __asm__("s_082fadb0");
extern const char id_srStorage[] __asm__("s_082f7b0c");
extern const char msg_srInvalid[] __asm__("s_082fc100");
extern const char msg_srStorage[] __asm__("s_082fc130");
extern const char msg_srReceived[] __asm__("s_082fc17c");
extern const char msg_srNew[] __asm__("s_082fc1d0");

int RcssMsgReceive_SMSReceived(struct RcssSrv *s, void *msg)
{
    int index = 0;
    const char *storage = 0;
    int ok = 1;
    int haveIndex;
    int haveStorage = 0;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_srInvalid);
        ok = 0;
    } else {
        haveIndex = RcssMsg_GetInteger(msg, id_srIndex, &index) == 0;
        if (GCFStruct_GetIdentifier(msg, id_srStorage, &storage) != 0) {
            ok = 0;
            CDispatcher_SendInfo2Router(s->owner, msg_srStorage);
        } else
            haveStorage = 1;
        if (haveIndex && haveStorage && index > 0) {
            s->grc->data.smsNew.storage = RcssEnum_ToValue(Rcss_smsStorageEnum, storage);
            s->grc->data.smsNew.index = index;
            if (GRemote_onSendResp(s->grc, 159, &s->grc->data.smsNew, 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_srReceived);
                ok = 0;
            }
        } else if (index == 0) {
            s->grc->data.smsNew.index = 0;
            if (GRemote_onSendResp(s->grc, 103, &s->grc->data.smsNew, 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_srNew);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
