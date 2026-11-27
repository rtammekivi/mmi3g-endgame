/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_CradleState(struct RcssSrv *s, const int *state) __asm__("FUN_0810f620");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char dst_setCradleState[] __asm__("s_082fee9c");
extern const char id_cradleState[] __asm__("s_082feed8");
extern const char val_attached[] __asm__("s_082feee8");
extern const char val_connected[] __asm__("s_082fef00");
extern const char msg_csNoGcf[] __asm__("s_082feeac");
extern const char msg_csAdd[] __asm__("s_082fef18");
extern const char msg_csSend[] __asm__("s_082fef54");

int RcssMsgSend_CradleState(struct RcssSrv *s, const int *state)
{
    char dst[52];
    void *gcf;
    int ok = 1;
    int r;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, dst_setCradleState);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_csNoGcf);
        ok = 0;
    } else {
        if (*state == 0)
            r = GCFStruct_AppendIdentFV(gcf, id_cradleState, val_attached);
        else
            r = GCFStruct_AppendIdentFV(gcf, id_cradleState, val_connected);
        if (r != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_csAdd);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_csSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
