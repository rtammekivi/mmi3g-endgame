/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

#define ID_PDU ((const char *)0x08301950)

struct RcssEnum;

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SmsWrite(struct RcssSrv *s, const char *pdu, int status) __asm__("FUN_08112a60");

extern const struct RcssEnum Rcss_smsStatusEnum[] __asm__("d_08303e98");
extern const char msg_swNoServer[] __asm__("s_08301d84");
extern const char msg_swParam[] __asm__("s_08301db8");
extern const char sfx_smsWrite[] __asm__("s_082f4950");
extern const char msg_swNoGcf[] __asm__("s_08301de0");
extern const char msg_swPdu[] __asm__("s_08301e08");
extern const char msg_swStatusType[] __asm__("s_08301e3c");
extern const char id_status[] __asm__("s_0830133c");
extern const char msg_swStatus[] __asm__("s_08301e6c");
extern const char msg_swSend[] __asm__("s_08301ea4");

int RcssMsgSend_SmsWrite(struct RcssSrv *s, const char *pdu, int status)
{
    int ok = 1;
    char dst[52];
    void *gcf;
    const char *name;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_swNoServer);
        ok = 0;
    } else if (pdu == 0) {
        CDispatcher_SendError2Router(s->owner, msg_swParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, sfx_smsWrite);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_swNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendStringFV(gcf, ID_PDU, pdu) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_swPdu);
            ok = 0;
        } else if ((name = RcssEnum_ToName(Rcss_smsStatusEnum, status)) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_swStatusType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_status, name) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_swStatus);
            ok = 0;
        }
        if (ok != 0 && RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_swSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
