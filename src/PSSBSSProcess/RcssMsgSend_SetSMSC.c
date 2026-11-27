/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssSmscReq {
    int type;
    char number[1];
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int RcssMsgSend_SetSMSC(struct RcssSrv *s, struct RcssSmscReq *req) __asm__("FUN_08110a3c");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char sfx_setSmsc[] __asm__("s_082ffbdc");
extern const char msg_setSmscGcf[] __asm__("s_082ffbe8");
extern const char id_number[] __asm__("s_082fae50");
extern const char id_type[] __asm__("s_082fc294");
extern const char msg_setSmscAppend[] __asm__("s_082ffc10");
extern const char msg_setSmscSend[] __asm__("s_082ffc3c");

int RcssMsgSend_SetSMSC(struct RcssSrv *s, struct RcssSmscReq *req)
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
    StarRec_PAL_strcat(name, sfx_setSmsc);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_setSmscGcf);
    } else {
        if (GCFStruct_AppendStringFV(gcf, id_number, req->number) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_setSmscAppend);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_type, req->type) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_setSmscAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_setSmscSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
