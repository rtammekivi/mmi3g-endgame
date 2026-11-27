/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int RcssMsgSend_MuteState(struct RcssSrv *s, const int *mute) __asm__("FUN_08110220");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char sfx_setMuteState[] __asm__("s_082f4580");
extern const char msg_muteGcf[] __asm__("s_082ff768");
extern const char id_muteOn[] __asm__("s_082f99a8");
extern const char id_muteOff[] __asm__("s_082f9998");
extern const char id_mode[] __asm__("s_082f74f8");
extern const char msg_muteAppend[] __asm__("s_082ff794");
extern const char msg_muteSend[] __asm__("s_082ff7c4");

int RcssMsgSend_MuteState(struct RcssSrv *s, const int *mute)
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
    StarRec_PAL_strcat(name, sfx_setMuteState);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_muteGcf);
    } else {
        if (GCFStruct_AppendIdentFV(gcf, id_mode, *mute != 0 ? id_muteOn : id_muteOff) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_muteAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_muteSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
