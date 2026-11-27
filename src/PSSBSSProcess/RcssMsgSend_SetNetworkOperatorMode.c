/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SetNetworkOperatorMode(struct RcssSrv *s, const char *mode) __asm__("FUN_0810f7d8");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char dst_selectNetworkOperator[] __asm__("s_082feff4");
extern const char msg_snoNoGcf[] __asm__("s_082fef88");
extern const char id_mode[] __asm__("s_082f74f8");
extern const char id_code[] __asm__("s_082f73d8");
extern const char val_selectAuto[] __asm__("s_082f5450");
extern const char val_selectManu[] __asm__("s_082f5464");
extern const char msg_snoMode[] __asm__("s_082ff00c");
extern const char msg_snoCode[] __asm__("s_082ff05c");
extern const char msg_snoSend[] __asm__("s_082ff0ac");

int RcssMsgSend_SetNetworkOperatorMode(struct RcssSrv *s, const char *mode)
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
        CDispatcher_SendError2Router(s->owner, msg_snoNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendStringFV(gcf, id_mode, *mode != 0 ? val_selectManu : val_selectAuto) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_snoMode);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_code, s->grc->data.oper.code) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_snoCode);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_snoSend);
            ok = 0;
        } else if (*mode != 0)
            s->grc->data.selectMode = 1;
        else
            s->grc->data.selectMode = 0;
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
