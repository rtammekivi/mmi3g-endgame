/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

#define ID_PDU ((const char *)0x08301950)

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SmsSend(struct RcssSrv *s, const char *pdu) __asm__("FUN_08112654");

extern const char msg_smsSendNoServer[] __asm__("s_083018cc");
extern const char msg_smsSendParam[] __asm__("s_08301900");
extern const char sfx_smsSend[] __asm__("s_082f4934");
extern const char msg_smsSendNoGcf[] __asm__("s_08301928");
extern const char msg_smsSendAppend[] __asm__("s_08301954");
extern const char msg_smsSendSend[] __asm__("s_08301988");

int RcssMsgSend_SmsSend(struct RcssSrv *s, const char *pdu)
{
    char dst[52];
    void *gcf;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsSendNoServer);
        ok = 0;
    } else if (pdu == 0) {
        CDispatcher_SendError2Router(s->owner, msg_smsSendParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, sfx_smsSend);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_smsSendNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendStringFV(gcf, ID_PDU, pdu) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_smsSendAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_smsSendSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
