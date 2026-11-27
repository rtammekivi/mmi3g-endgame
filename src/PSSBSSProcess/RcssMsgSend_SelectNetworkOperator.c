/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SelectNetworkOperator(struct RcssSrv *s, const char *code) __asm__("FUN_0810f91c");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char dst_selectNetworkOperator[] __asm__("s_082feff4");
extern const char msg_selnNoGcf[] __asm__("s_082fef88");
extern const char id_mode[] __asm__("s_082f74f8");
extern const char id_code[] __asm__("s_082f73d8");
extern const char val_selectManu[] __asm__("s_082f5464");
extern const char msg_selnMode[] __asm__("s_082ff0f4");
extern const char msg_selnCode[] __asm__("s_082ff140");
extern const char msg_selnSend[] __asm__("s_082ff18c");

int RcssMsgSend_SelectNetworkOperator(struct RcssSrv *s, const char *code)
{
    char dst[52];
    void *gcf;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, dst_selectNetworkOperator);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_selnNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendStringFV(gcf, id_mode, val_selectManu) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_selnMode);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_code, code) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_selnCode);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_selnSend);
            ok = 0;
        } else
            s->grc->data.selectMode = 1;
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
