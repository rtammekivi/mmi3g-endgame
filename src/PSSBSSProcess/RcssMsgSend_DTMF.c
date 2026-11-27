/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_DTMF(struct RcssSrv *s, const char *sequence) __asm__("FUN_0810f2e0");

extern const char msg_noServer[] __asm__("s_082fe390");
extern const char id_dtmfSuffix[] __asm__("s_082fec84");
extern const char msg_dtmfNoGcf[] __asm__("s_082fec90");
extern const char id_sequence[] __asm__("s_082fecb4");
extern const char msg_dtmfAppend[] __asm__("s_082fecc0");
extern const char msg_dtmfSend[] __asm__("s_082fece8");

int RcssMsgSend_DTMF(struct RcssSrv *s, const char *sequence)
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
    StarRec_PAL_strcat(dst, id_dtmfSuffix);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_dtmfNoGcf);
    } else {
        if (GCFStruct_AppendStringFV(gcf, id_sequence, sequence) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_dtmfAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_dtmfSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
