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
int RcssMsgSend_SmsDelete(struct RcssSrv *s, int *index, int status) __asm__("FUN_08112484");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const struct RcssEnum Rcss_smsDeleteStatusEnum[] __asm__("d_08303e60");
extern const char msg_smsDelNoServer[] __asm__("s_083016f4");
extern const char msg_smsDelParam[] __asm__("s_08301728");
extern const char cmd_smsDelete[] __asm__("s_08301750");
extern const char id_storage[] __asm__("s_082f7b0c");
extern const char id_index[] __asm__("s_082fadb0");
extern const char id_status[] __asm__("s_0830133c");
extern const char msg_smsDelNoGcf[] __asm__("s_0830175c");
extern const char msg_smsDelType[] __asm__("s_08301788");
extern const char msg_smsDelAppendType[] __asm__("s_083017bc");
extern const char msg_smsDelAppendIdx[] __asm__("s_083017fc");
extern const char msg_smsDelStatus[] __asm__("s_08301834");
extern const char msg_smsDelAppendStatus[] __asm__("s_08301864");
extern const char msg_smsDelSend[] __asm__("s_0830189c");

int RcssMsgSend_SmsDelete(struct RcssSrv *s, int *index, int status)
{
    char dst[52];
    void *gcf;
    const char *name;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsDelNoServer);
        ok = 0;
    } else if (index == 0 && status == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsDelParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, cmd_smsDelete);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_smsDelNoGcf);
        ok = 0;
    } else {
        name = RcssEnum_ToName(Rcss_smsStorageEnum, 0);
        if (name == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_smsDelType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_storage, name) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_smsDelAppendType);
            ok = 0;
        } else if (status == 0) {
            if (GCFStruct_AppendIntFV(gcf, id_index, *index) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_smsDelAppendIdx);
                ok = 0;
            }
        } else {
            name = RcssEnum_ToName(Rcss_smsDeleteStatusEnum, status);
            if (name == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_smsDelStatus);
                ok = 0;
            } else if (GCFStruct_AppendIdentFV(gcf, id_status, name) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_smsDelAppendStatus);
                ok = 0;
            }
        }
        if (ok != 0) {
            if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_smsDelSend);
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
