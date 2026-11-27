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
int RcssMsgSend_SmsRead(struct RcssSrv *s, int *index) __asm__("FUN_08112330");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const char msg_smsReadNoServer[] __asm__("s_08301590");
extern const char msg_smsReadNull[] __asm__("s_083015c4");
extern const char cmd_smsReadDetail[] __asm__("s_082f4924");
extern const char id_storage[] __asm__("s_082f7b0c");
extern const char id_index[] __asm__("s_082fadb0");
extern const char msg_smsReadNoGcf[] __asm__("s_083015f4");
extern const char msg_smsReadType[] __asm__("s_0830161c");
extern const char msg_smsReadAppendType[] __asm__("s_08301650");
extern const char msg_smsReadAppendIdx[] __asm__("s_0830168c");
extern const char msg_smsReadSend[] __asm__("s_083016c4");

int RcssMsgSend_SmsRead(struct RcssSrv *s, int *index)
{
    char dst[52];
    void *gcf;
    const char *name;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsReadNoServer);
        ok = 0;
    } else if (index == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsReadNull);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, cmd_smsReadDetail);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_smsReadNoGcf);
        ok = 0;
    } else {
        name = RcssEnum_ToName(Rcss_smsStorageEnum, 0);
        if (name == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_smsReadType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_storage, name) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_smsReadAppendType);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_index, *index) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_smsReadAppendIdx);
            ok = 0;
        }
        if (ok != 0) {
            if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_smsReadSend);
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
