/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssCallForwardReq {
    int reason;
    int mode;
    unsigned char cls;
    char number[40];
    unsigned char time;
    unsigned char type;
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int RcssMsgSend_CallForward(struct RcssSrv *s, struct RcssCallForwardReq *req) __asm__("FUN_08110498");

extern const struct RcssEnum Rcss_cfReasonEnum[] __asm__("d_083040f0");
extern const struct RcssEnum Rcss_cfModeEnum[] __asm__("d_083040c0");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char sfx_callForward[] __asm__("s_082f4608");
extern const char msg_cfGcf[] __asm__("s_082ff88c");
extern const char id_reason[] __asm__("s_082ff8b8");
extern const char id_mode[] __asm__("s_082f74f8");
extern const char id_number[] __asm__("s_082fae50");
extern const char id_type[] __asm__("s_082fc294");
extern const char msg_cfAppend[] __asm__("s_082ff8c0");
extern const char id_class[] __asm__("s_082ff850");
extern const char msg_cfAppendClass[] __asm__("s_082ff8f0");
extern const char id_time[] __asm__("s_082fc708");
extern const char msg_cfSend[] __asm__("s_082ff930");

int RcssMsgSend_CallForward(struct RcssSrv *s, struct RcssCallForwardReq *req)
{
    void *gcf;
    int ok = 1;
    char name[52];

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(name, s->server);
    StarRec_PAL_strcat(name, sfx_callForward);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_cfGcf);
    } else {
        if (GCFStruct_AppendIdentFV(gcf, id_reason, RcssEnum_ToName(Rcss_cfReasonEnum, req->reason)) != 0
            || GCFStruct_AppendIdentFV(gcf, id_mode, RcssEnum_ToName(Rcss_cfModeEnum, req->mode)) != 0
            || (req->mode != 2
                && (GCFStruct_AppendStringFV(gcf, id_number, req->number) != 0
                    || GCFStruct_AppendIntFV(gcf, id_type, req->type) != 0))) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_cfAppend);
        }
        if (ok != 0) {
            if (GCFStruct_AppendIntFV(gcf, id_class, req->cls) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cfAppendClass);
                ok = 0;
            }
            if (req->reason == 2) {
                if (GCFStruct_AppendIntFV(gcf, id_time, req->time) != 0) {
                    __asm__ volatile ("" : : "r" (req));
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_cfAppend);
                    ok = 0;
                }
            }
            if (ok != 0) {
                if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_cfSend);
                    ok = 0;
                }
            }
            if (ok == 0)
                GCFStruct_FreeGCFStruct(gcf);
        } else
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}

