/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RcssMsgSend_GetMissedCalls(struct RcssSrv *s, const int *keep) __asm__("FUN_08110890");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char sfx_getMissedCalls[] __asm__("s_082f4654");
extern const char msg_gmcGcf[] __asm__("s_082ffae4");
extern const char id_reset[] __asm__("s_082ffb14");
extern const char msg_gmcAppend[] __asm__("s_082ffb1c");
extern const char msg_gmcSend[] __asm__("s_082ffb50");

int RcssMsgSend_GetMissedCalls(struct RcssSrv *s, const int *keep)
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
    StarRec_PAL_strcat(name, sfx_getMissedCalls);
    gcf = GcfClient_GetGcfStruct(s, name);
    if (gcf == 0) {
        ok = 0;
        CDispatcher_SendError2Router(s->owner, msg_gmcGcf);
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_reset, keep != 0 && *keep == 0) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_gmcAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_gmcSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
