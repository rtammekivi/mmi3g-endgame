/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_Hangup(struct RcssSrv *s, void *msg) __asm__("FUN_0810edb8");
int RcssMsgSend_HangupCall(struct RcssSrv *s, const unsigned char *callId) __asm__("FUN_0810ee1c");

extern const char msg_noServer[] __asm__("s_082fe390");
extern const char msg_hangupInactive[] __asm__("s_082fea08");
extern const char id_hangupSuffix[] __asm__("s_082fea58");
extern const char msg_hangupNoGcf[] __asm__("s_082fea60");
extern const char id_callId[] __asm__("s_082fea8c");
extern const char msg_hangupAppend[] __asm__("s_082fea94");
extern const char msg_hangupSend[] __asm__("s_082feac4");

int RcssMsgSend_HangupCall(struct RcssSrv *s, const unsigned char *callId)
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
    if (*callId != 0xff && s->grc->data.call[*callId - 1].used == 0) {
        CDispatcher_SendError2Router(s->owner, msg_hangupInactive);
        return RcssMsgSend_Hangup(s, 0);
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, id_hangupSuffix);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_hangupNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_callId, *callId) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_hangupAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_hangupSend);
            ok = 0;
        } else {
            s->grc->data.call[*callId - 1].state = 9;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
