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
int RcssMsgSend_SmsChangeState(struct RcssSrv *s, int *status, int index) __asm__("FUN_081121b8");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const struct RcssEnum Rcss_smsStatusEnum[] __asm__("d_08303e98");
extern const char msg_smsCsNoServer[] __asm__("s_083013b4");
extern const char cmd_changeState[] __asm__("s_083013ec");
extern const char id_storage[] __asm__("s_082f7b0c");
extern const char id_index[] __asm__("s_082fadb0");
extern const char id_status[] __asm__("s_0830133c");
extern const char msg_smsCsNoGcf[] __asm__("s_083013fc");
extern const char msg_smsCsType[] __asm__("s_0830142c");
extern const char msg_smsCsAppendType[] __asm__("s_08301468");
extern const char msg_smsCsAppendIdx[] __asm__("s_083014ac");
extern const char msg_smsCsStatus[] __asm__("s_083014e8");
extern const char msg_smsCsAppendStatus[] __asm__("s_0830151c");
extern const char msg_smsCsSend[] __asm__("s_0830155c");

int RcssMsgSend_SmsChangeState(struct RcssSrv *s, int *status, int index)
{
    char dst[52];
    void *gcf;
    const char *name;
    int ok = 1;
    int st = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsCsNoServer);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    if (status != 0)
        st = *status;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, cmd_changeState);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsCsNoGcf);
        ok = 0;
    } else if ((name = RcssEnum_ToName(Rcss_smsStorageEnum, 0)) == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsCsType);
        ok = 0;
    } else if (GCFStruct_AppendIdentFV(gcf, id_storage, name) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsCsAppendType);
        ok = 0;
    } else if (GCFStruct_AppendIntFV(gcf, id_index, index) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsCsAppendIdx);
        ok = 0;
    } else if ((name = RcssEnum_ToName(Rcss_smsStatusEnum, st)) == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsCsStatus);
        ok = 0;
    } else if (GCFStruct_AppendIdentFV(gcf, id_status, name) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsCsAppendStatus);
        ok = 0;
    }
    if (ok != 0) {
        if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_smsCsSend);
            ok = 0;
        }
    }
    if (ok == 0)
        GCFStruct_FreeGCFStruct(gcf);
    if (ok != 0)
        return 2;
    return 0;
}
