/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SmsSendStored(struct RcssSrv *s, int *index) __asm__("FUN_08112914");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const char msg_sssNoServer[] __asm__("s_08301c04");
extern const char msg_sssParam[] __asm__("s_08301c3c");
extern const char sfx_smsSendStored[] __asm__("s_082f4940");
extern const char msg_sssNoGcf[] __asm__("s_08301c68");
extern const char msg_sssStorageType[] __asm__("s_08301c98");
extern const char id_storage[] __asm__("s_082f7b0c");
extern const char msg_sssStorage[] __asm__("s_08301cd0");
extern const char id_index[] __asm__("s_082fadb0");
extern const char msg_sssIndex[] __asm__("s_08301d14");
extern const char msg_sssSend[] __asm__("s_08301d50");

int RcssMsgSend_SmsSendStored(struct RcssSrv *s, int *index)
{
    int ok = 1;
    char dst[52];
    void *gcf;
    const char *storage;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sssNoServer);
        ok = 0;
    } else if (index == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sssParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, sfx_smsSendStored);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_sssNoGcf);
        ok = 0;
    } else {
        storage = RcssEnum_ToName(Rcss_smsStorageEnum, 0);
        if (storage == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sssStorageType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_storage, storage) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sssStorage);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_index, *index) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sssIndex);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sssSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
