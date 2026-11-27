/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_MPYRelease(struct RcssSrv *s, void *msg) __asm__("FUN_0810ed00");

extern const char msg_noServer[] __asm__("s_082fe390");
extern const char id_mpyReleaseSuffix[] __asm__("s_082fe99c");
extern const char msg_mpyReleaseNoGcf[] __asm__("s_082fe9ac");
extern const char msg_mpyReleaseSend[] __asm__("s_082fe9d8");

int RcssMsgSend_MPYRelease(struct RcssSrv *s, void *msg)
{
    char dst[52];
    void *gcf;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, id_mpyReleaseSuffix);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_mpyReleaseNoGcf);
    } else {
        if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_mpyReleaseSend);
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
