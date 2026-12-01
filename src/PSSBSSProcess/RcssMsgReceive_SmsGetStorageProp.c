/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
int RcssMsgReceive_SmsGetStorageProp(struct RcssSrv *s, void *msg) __asm__("FUN_081096bc");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const struct RcssEnum Rcss_smsMemEnum[] __asm__("d_08303ec8");
extern const char msg_gspInvalid[] __asm__("s_082f7ad8");
extern const char id_storage[] __asm__("s_082f7b0c");
extern const char msg_gspStorage[] __asm__("s_082f7b14");
extern const char id_memId[] __asm__("s_082f7b88");
extern const char msg_gspMemId[] __asm__("s_082f7b90");
extern const char id_used[] __asm__("s_082f7be0");
extern const char msg_gspUsed[] __asm__("s_082f7be8");
extern const char id_total[] __asm__("s_082f7c34");
extern const char msg_gspTotal[] __asm__("s_082f7c3c");
extern const char msg_gspResp[] __asm__("s_082f7c88");

int RcssMsgReceive_SmsGetStorageProp(struct RcssSrv *s, void *msg)
{
    int ok = 1;
    int storage = 0;
    int mem = 3;
    const char *storageId = 0;
    const char *memId = 0;
    int *used = 0;
    int *total = 0;
    struct GRemoteCtrl *grc;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_gspInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetIdentifier(msg, id_storage, &storageId) != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_gspStorage);
        else
            storage = RcssEnum_ToValue(Rcss_smsStorageEnum, storageId);
        if (GCFStruct_GetIdentifier(msg, id_memId, &memId) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_gspMemId);
            ok = 0;
        } else
            mem = RcssEnum_ToValue(Rcss_smsMemEnum, memId);
        if (GCFStruct_GetInteger(msg, id_used, &used) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_gspUsed);
            ok = 0;
        } else if (GCFStruct_GetInteger(msg, id_total, &total) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_gspTotal);
            ok = 0;
        } else {
            if (ok == 0)
                return 0;
            grc = s->grc;
            grc->data.sms[mem].used = *used;
            grc->data.sms[mem].total = *total;
            *(long *)&grc->data.sms[mem].storage = storage;
            if (GRemote_onSendResp(grc, 0xa0, &grc->data.sms[mem], 0) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_gspResp);
                ok = 0;
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
