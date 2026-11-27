/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_AbReadDetails(struct RcssSrv *s, int *entryId) __asm__("FUN_0811324c");

extern const char msg_ardNoServer[] __asm__("s_083024cc");
extern const char msg_ardParam[] __asm__("s_08302504");
extern const char sfx_getDetails[] __asm__("s_082f4a04");
extern const char msg_ardNoGcf[] __asm__("s_08302530");
extern const char id_entryId[] __asm__("s_082faef4");
extern const char msg_ardEntryId[] __asm__("s_08302560");
extern const char msg_ardSend[] __asm__("s_083025a0");

int RcssMsgSend_AbReadDetails(struct RcssSrv *s, int *entryId)
{
    char dst[52];
    void *gcf;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_ardNoServer);
        ok = 0;
    } else if (entryId == 0) {
        CDispatcher_SendError2Router(s->owner, msg_ardParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, sfx_getDetails);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_ardNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_entryId, *entryId) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_ardEntryId);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_ardSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
