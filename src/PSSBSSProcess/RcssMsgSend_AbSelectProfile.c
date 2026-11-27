/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_AbSelectProfile(struct RcssSrv *s, const char *passwd, int profileId) __asm__("FUN_08112bbc");

extern const char msg_aspNoServer[] __asm__("s_08301ed4");
extern const char msg_aspParam[] __asm__("s_08301f10");
extern const char sfx_profileSelect[] __asm__("s_08301f40");
extern const char msg_aspNoGcf[] __asm__("s_08301f50");
extern const char id_profileId[] __asm__("s_082fd0b4");
extern const char msg_aspProfileId[] __asm__("s_08301f80");
extern const char id_passwd[] __asm__("s_082f4ba4");
extern const char msg_aspPasswd[] __asm__("s_08301fc0");
extern const char msg_aspSend[] __asm__("s_08301ffc");

int RcssMsgSend_AbSelectProfile(struct RcssSrv *s, const char *passwd, int profileId)
{
    int ok = 1;
    char dst[52];
    void *gcf;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_aspNoServer);
        ok = 0;
    } else if (passwd == 0) {
        CDispatcher_SendError2Router(s->owner, msg_aspParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, sfx_profileSelect);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_aspNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_profileId, profileId) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_aspProfileId);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_passwd, passwd) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_aspPasswd);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_aspSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
