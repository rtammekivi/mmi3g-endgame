/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssAbDelete {
    int entryId;
    int hash;
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_AbDelete(struct RcssSrv *s, struct RcssAbDelete *d) __asm__("FUN_0811411c");

extern const char msg_adNoServer[] __asm__("s_08303464");
extern const char msg_adParam[] __asm__("s_08303498");
extern const char id_adSuffix[] __asm__("s_083034c0");
extern const char msg_adNoGcf[] __asm__("s_083034cc");
extern const char id_adEntryId[] __asm__("s_082faef4");
extern const char msg_adEntryId[] __asm__("s_083034f4");
extern const char id_adHash[] __asm__("s_082fd1f8");
extern const char msg_adHash[] __asm__("s_0830352c");
extern const char msg_adSend[] __asm__("s_08303560");

int RcssMsgSend_AbDelete(struct RcssSrv *s, struct RcssAbDelete *d)
{
    char dst[52];
    int ok = 1;
    void *gcf;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_adNoServer);
        ok = 0;
    } else if (d == 0) {
        CDispatcher_SendError2Router(s->owner, msg_adParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, id_adSuffix);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_adNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_adEntryId, d->entryId) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_adEntryId);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_adHash, d->hash) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_adHash);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_adSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
