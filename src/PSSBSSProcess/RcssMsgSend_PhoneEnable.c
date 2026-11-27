/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssPhoneEnable {
    int type;
    char code[1];
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_PhoneEnable(struct RcssSrv *s, const struct RcssPhoneEnable *pe) __asm__("FUN_0810e934");

extern const struct RcssEnum Rcss_lockTypeEnum[] __asm__("d_08304390");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char dst_unlock[] __asm__("s_082fe728");
extern const char msg_peNoGcf[] __asm__("s_082fe730");
extern const char id_lockCodeType[] __asm__("s_082fe75c");
extern const char str_locktypePin[] __asm__("s_082f5610");
extern const char msg_peType[] __asm__("s_082fe76c");
extern const char msg_peAdd[] __asm__("s_082fe79c");
extern const char id_lockCode[] __asm__("s_082fe7cc");
extern const char msg_peCode[] __asm__("s_082fe7d8");
extern const char msg_peSend[] __asm__("s_082fe810");

int RcssMsgSend_PhoneEnable(struct RcssSrv *s, const struct RcssPhoneEnable *pe)
{
    char dst[52];
    void *gcf;
    const char *type;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, dst_unlock);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_peNoGcf);
        return 0;
    }
    if (GCFStruct_AppendIdentFV(gcf, id_lockCodeType, str_locktypePin) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_peAdd);
        ok = 0;
    } else if ((type = RcssEnum_ToName(Rcss_lockTypeEnum, pe->type)) == 0) {
        CDispatcher_SendError2Router(s->owner, msg_peType);
        ok = 0;
    } else if (GCFStruct_AppendIdentFV(gcf, id_lockCodeType, type) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_peAdd);
        ok = 0;
    } else if (GCFStruct_AppendStringFV(gcf, id_lockCode, pe->code) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_peCode);
        ok = 0;
    } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
        CDispatcher_SendError2Router(s->owner, msg_peSend);
        ok = 0;
    } else
        s->grc->data.f304 = 4;
    if (ok != 0)
        return 2;
    GCFStruct_FreeGCFStruct(gcf);
    return 0;
}
