/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssTextSms {
    int storage;
    int index;
    int status;
    char smsc[20];
    char name[41];
    char number[41];
    char timestamp[54];
    int zone;
    int f172;
    const char *text;
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SmsSendText(struct RcssSrv *s, struct RcssTextSms *sms) __asm__("FUN_08112754");

extern const char msg_sstNoServer[] __asm__("s_083019b8");
extern const char msg_sstParam[] __asm__("s_083019f0");
extern const char sfx_smsSend[] __asm__("s_082f4934");
extern const char msg_sstNoGcf[] __asm__("s_08301a1c");
extern const char id_serviceCenter[] __asm__("s_082f898c");
extern const char msg_sstSmsc[] __asm__("s_08301a48");
extern const char id_timestamp[] __asm__("s_08301a8c");
extern const char msg_sstTimestamp[] __asm__("s_08301a98");
extern const char id_timezone[] __asm__("s_08301ad8");
extern const char msg_sstZone[] __asm__("s_08301ae4");
extern const char id_name[] __asm__("s_082f7434");
extern const char msg_sstName[] __asm__("s_08301b1c");
extern const char id_number[] __asm__("s_082fae50");
extern const char msg_sstNumber[] __asm__("s_08301b54");
extern const char id_text[] __asm__("s_08301b90");
extern const char msg_sstText[] __asm__("s_08301b98");
extern const char msg_sstSend[] __asm__("s_08301bd0");

int RcssMsgSend_SmsSendText(struct RcssSrv *s, struct RcssTextSms *sms)
{
    char dst[52];
    void *gcf;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sstNoServer);
        ok = 0;
    } else if (sms == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sstParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, sfx_smsSend);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_sstNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendStringFV(gcf, id_serviceCenter, sms->smsc) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sstSmsc);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_timestamp, sms->timestamp) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sstTimestamp);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_timezone, sms->zone) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sstZone);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_name, sms->name) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sstName);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_number, sms->number) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sstNumber);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_text, sms->text) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sstText);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sstSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
