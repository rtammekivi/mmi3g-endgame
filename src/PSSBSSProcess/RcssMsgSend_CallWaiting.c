/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssCallWaitingReq {
    int mode;
    int cls;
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
int RcssMsgSend_CallWaiting(struct RcssSrv *s, struct RcssCallWaitingReq *req) __asm__("FUN_08110654");

extern const struct RcssEnum Rcss_cfModeEnum[] __asm__("d_083040c0");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char sfx_callWaiting[] __asm__("s_082f462c");
extern const char msg_cwGcf[] __asm__("s_082ff964");
extern const char id_mode[] __asm__("s_082f74f8");
extern const char id_class[] __asm__("s_082ff850");
extern const char msg_cwAppend[] __asm__("s_082ff990");
extern const char msg_cwAppendClass[] __asm__("s_082ff9c0");
extern const char msg_cwSend[] __asm__("s_082ffa00");

int RcssMsgSend_CallWaiting(struct RcssSrv *s, struct RcssCallWaitingReq *req)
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
    StarRec_PAL_strcat(name, sfx_callWaiting);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_cwGcf);
    } else {
        if (GCFStruct_AppendIdentFV(gcf, id_mode, RcssEnum_ToName(Rcss_cfModeEnum, req->mode)) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_cwAppend);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_class, req->cls) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_cwAppendClass);
            ok = 0;
        }
        if (ok != 0) {
            if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_cwSend);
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
