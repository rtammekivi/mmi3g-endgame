/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfStruct(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SmsGetBufferState(struct RcssSrv *s) __asm__("FUN_08111e10");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const char msg_smsBufNoServer[] __asm__("s_08300f98");
extern const char cmd_smsGetBufferState[] __asm__("s_082f4898");
extern const char id_storage[] __asm__("s_082f7b0c");
extern const char msg_smsBufNoGcf[] __asm__("s_08300fd4");
extern const char msg_smsBufType[] __asm__("s_08301008");
extern const char msg_smsBufAppend[] __asm__("s_08301044");
extern const char msg_smsBufSend[] __asm__("s_0830108c");

int RcssMsgSend_SmsGetBufferState(struct RcssSrv *s)
{
    char dst[52];
    void *gcf;
    const char *name;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsBufNoServer);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, cmd_smsGetBufferState);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsBufNoGcf);
        ok = 0;
    } else {
        name = RcssEnum_ToName(Rcss_smsStorageEnum, 0);
        if (name == 0) {
            CDispatcher_SendError2Router(s->owner, msg_smsBufType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_storage, name) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_smsBufAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_smsBufSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
