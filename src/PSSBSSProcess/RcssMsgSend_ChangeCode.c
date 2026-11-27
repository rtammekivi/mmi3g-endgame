/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssChangeCodeReq {
    int type;
    char newCode[21];
    char code[21];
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
int RcssMsgSend_ChangeCode(struct RcssSrv *s, struct RcssChangeCodeReq *req) __asm__("FUN_08110774");

extern const struct RcssEnum Rcss_lockTypeEnum[] __asm__("d_08304390");
extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char sfx_changeUnlockCode[] __asm__("s_082ffa34");
extern const char msg_ccGcf[] __asm__("s_082ffa48");
extern const char id_lockCodeType[] __asm__("s_082fe75c");
extern const char id_newLockCode[] __asm__("s_082ffa74");
extern const char id_lockCode[] __asm__("s_082fe7cc");
extern const char msg_ccAppend[] __asm__("s_082ffa84");
extern const char msg_ccSend[] __asm__("s_082ffab4");

int RcssMsgSend_ChangeCode(struct RcssSrv *s, struct RcssChangeCodeReq *req)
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
    StarRec_PAL_strcat(name, sfx_changeUnlockCode);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_ccGcf);
    } else {
        if (GCFStruct_AppendIdentFV(gcf, id_lockCodeType, RcssEnum_ToName(Rcss_lockTypeEnum, req->type)) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_ccAppend);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_newLockCode, req->newCode) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_ccAppend);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_lockCode, req->code) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_ccAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_ccSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
