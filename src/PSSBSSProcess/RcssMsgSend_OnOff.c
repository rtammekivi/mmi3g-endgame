/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_OnOff(struct RcssSrv *s, const int *on) __asm__("FUN_08110058");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char sfx_switchOn[] __asm__("s_082f4568");
extern const char sfx_switchOff[] __asm__("s_082f4574");
extern const char msg_onOffGcf[] __asm__("s_082ff650");
extern const char msg_onOffSend[] __asm__("s_082ff678");

int RcssMsgSend_OnOff(struct RcssSrv *s, const int *on)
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
    if (*on != 0)
        StarRec_PAL_strcat(name, sfx_switchOn);
    else
        StarRec_PAL_strcat(name, sfx_switchOff);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_onOffGcf);
        ok = 0;
    } else {
        if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_onOffSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
