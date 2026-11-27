/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssSmsSettingsReq {
    int pad;
    int periode;
    int report;
    int store;
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RcssMsgSend_SmsSettings(struct RcssSrv *s, struct RcssSmsSettingsReq *req) __asm__("FUN_08110cdc");

extern const char msg_ssNoServer[] __asm__("s_082ffd84");
extern const char msg_ssNull[] __asm__("s_082ffdbc");
extern const char sfx_smsSettings[] __asm__("s_082f486c");
extern const char msg_ssGcf[] __asm__("s_082ffde8");
extern const char id_periode[] __asm__("s_082fc358");
extern const char id_report[] __asm__("s_082fc3a0");
extern const char id_store[] __asm__("s_082fc3e8");
extern const char msg_ssAppend[] __asm__("s_082ffe14");
extern const char msg_ssSend[] __asm__("s_082ffe44");

int RcssMsgSend_SmsSettings(struct RcssSrv *s, struct RcssSmsSettingsReq *req)
{
    void *gcf;
    int ok = 1;
    char name[52];

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_ssNoServer);
        return 0;
    }
    if (req == 0) {
        CDispatcher_SendError2Router(s->owner, msg_ssNull);
        return 0;
    }
    StarRec_PAL_strcpy(name, s->server);
    StarRec_PAL_strcat(name, sfx_smsSettings);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_ssGcf);
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_periode, req->periode) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_ssAppend);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_report, req->report) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_ssAppend);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_store, req->store) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_ssAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_ssSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
