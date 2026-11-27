/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int RemoteCtrl_SendGcfStruct(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_HspVolumeReport(struct RcssSrv *s, int *volume) __asm__("FUN_08111d20");

extern const char msg_noBthsServer[] __asm__("s_082fe390");
extern const char cmd_volumeReport[] __asm__("s_08300e9c");
extern const char id_volume[] __asm__("s_08300f14");
extern const char msg_hspVolNoGcf[] __asm__("s_08300eac");
extern const char msg_hspVolNull[] __asm__("s_08300edc");
extern const char msg_hspVolAppend[] __asm__("s_08300f1c");
extern const char msg_hspVolSend[] __asm__("s_08300f60");

int RcssMsgSend_HspVolumeReport(struct RcssSrv *s, int *volume)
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
    StarRec_PAL_strcat(dst, cmd_volumeReport);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        CDispatcher_SendError2Router(s->owner, msg_hspVolNoGcf);
        ok = 0;
    } else {
        if (volume == 0) {
            CDispatcher_SendError2Router(s->owner, msg_hspVolNull);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_volume, *volume) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_hspVolAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfStruct(s, gcf) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_hspVolSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
