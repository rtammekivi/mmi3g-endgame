/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_GetStates(struct RcssSrv *s, void *arg) __asm__("FUN_0810e884");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char dst_getStates[] __asm__("s_082f4a58");
extern const char msg_gsNoGcf[] __asm__("s_082fe6cc");
extern const char msg_gsSend[] __asm__("s_082fe6f8");

int RcssMsgSend_GetStates(struct RcssSrv *s, void *arg)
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
    StarRec_PAL_strcat(dst, dst_getStates);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_gsNoGcf);
        return 0;
    }
    if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
        CDispatcher_SendError2Router(s->owner, msg_gsSend);
        ok = 0;
    }
    if (ok != 0)
        return 2;
    GCFStruct_FreeGCFStruct(gcf);
    return 0;
}
