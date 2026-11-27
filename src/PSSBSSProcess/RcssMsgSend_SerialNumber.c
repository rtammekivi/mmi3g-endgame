/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SerialNumber(struct RcssSrv *s, void *data) __asm__("FUN_0810ff40");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char sfx_readSimId[] __asm__("s_082f4524");
extern const char sfx_readImei[] __asm__("s_082f455c");
extern const char msg_serial1Gcf[] __asm__("s_082ff588");
extern const char msg_serial1Send[] __asm__("s_082ff5b8");
extern const char msg_serial2Gcf[] __asm__("s_082ff5ec");
extern const char msg_serial2Send[] __asm__("s_082ff61c");

int RcssMsgSend_SerialNumber(struct RcssSrv *s, void *data)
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
    StarRec_PAL_strcat(name, sfx_readSimId);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_serial1Gcf);
    } else {
        if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            ok = 0;
            CDispatcher_SendError2Router(s->owner, msg_serial1Send);
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    StarRec_PAL_strcpy(name, s->server);
    StarRec_PAL_strcat(name, sfx_readImei);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_serial2Gcf);
        ok = 0;
    } else {
        if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_serial2Send);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
