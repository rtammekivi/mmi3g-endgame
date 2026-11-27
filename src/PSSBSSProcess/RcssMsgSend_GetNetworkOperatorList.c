/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_GetNetworkOperatorList(struct RcssSrv *s, void *arg) __asm__("FUN_0810fa2c");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char dst_readOperatorList[] __asm__("s_082f44ec");
extern const char id_maxCount[] __asm__("s_082ff1d4");
extern const char msg_nolNoGcf[] __asm__("s_082fef88");
extern const char msg_nolMax[] __asm__("s_082ff1e0");
extern const char msg_nolSend[] __asm__("s_082ff22c");

int RcssMsgSend_GetNetworkOperatorList(struct RcssSrv *s, void *arg)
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
    StarRec_PAL_strcat(dst, dst_readOperatorList);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_nolNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_maxCount, 25) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_nolMax);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_nolSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
