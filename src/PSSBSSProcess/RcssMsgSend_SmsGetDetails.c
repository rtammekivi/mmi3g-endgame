/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfStruct(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SmsGetDetails(struct RcssSrv *s, int *status, int index) __asm__("FUN_08112010");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const struct RcssEnum Rcss_smsStatusEnum[] __asm__("d_08303e98");
extern const char msg_smsDetNoServer[] __asm__("s_083011e8");
extern const char cmd_smsGetDetail[] __asm__("s_082f4900");
extern const char cmd_smsGetDetailByState[] __asm__("s_082f4910");
extern const char id_storage[] __asm__("s_082f7b0c");
extern const char id_index[] __asm__("s_082fadb0");
extern const char id_status[] __asm__("s_0830133c");
extern const char msg_smsDetNoGcf[] __asm__("s_08301220");
extern const char msg_smsDetType[] __asm__("s_08301250");
extern const char msg_smsDetAppendType[] __asm__("s_08301288");
extern const char msg_smsDetAppendIdx[] __asm__("s_083012cc");
extern const char msg_smsDetStatus[] __asm__("s_08301308");
extern const char msg_smsDetAppendStatus[] __asm__("s_08301344");
extern const char msg_smsDetSend[] __asm__("s_08301380");

int RcssMsgSend_SmsGetDetails(struct RcssSrv *s, int *status, int index)
{
    char dst[52];
    void *gcf;
    const char *name;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsDetNoServer);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    if (status == 0)
        StarRec_PAL_strcat(dst, cmd_smsGetDetail);
    else
        StarRec_PAL_strcat(dst, cmd_smsGetDetailByState);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_smsDetNoGcf);
        ok = 0;
    } else {
        name = RcssEnum_ToName(Rcss_smsStorageEnum, 0);
        if (name == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_smsDetType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_storage, name) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_smsDetAppendType);
            ok = 0;
        } else if (status == 0) {
            if (GCFStruct_AppendIntFV(gcf, id_index, index) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_smsDetAppendIdx);
                ok = 0;
            }
        } else {
            name = RcssEnum_ToName(Rcss_smsStatusEnum, *status);
            if (name == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_smsDetStatus);
                ok = 0;
            } else if (GCFStruct_AppendIdentFV(gcf, id_status, name) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_smsDetAppendStatus);
                ok = 0;
            }
        }
        if (ok != 0) {
            if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_smsDetSend);
                ok = 0;
            }
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
