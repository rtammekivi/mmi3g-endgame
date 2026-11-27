/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_MemoryDial(struct RcssSrv *s, const int *index) __asm__("FUN_0810fcf0");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char dst_memoryDial[] __asm__("s_082ff438");
extern const char id_index[] __asm__("s_082fadb0");
extern const char msg_mdNoGcf[] __asm__("s_082ff444");
extern const char msg_mdAppend[] __asm__("s_082ff470");
extern const char msg_mdSend[] __asm__("s_082ff4a4");

int RcssMsgSend_MemoryDial(struct RcssSrv *s, const int *index)
{
    char dst[52];
    void *gcf;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_noBthsServer);
        return 0;
    }
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, dst_memoryDial);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_mdNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_index, *index) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_mdAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_mdSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
