/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SwdlReadFile(struct RcssSrv *s, int *size) __asm__("FUN_08114798");

extern const char msg_srfNoServer[] __asm__("s_08303aec");
extern const char msg_srfParam[] __asm__("s_08303b24");
extern const char id_srfSuffix[] __asm__("s_082f4abc");
extern const char msg_srfNoGcf[] __asm__("s_08303b50");
extern const char id_srfCodec[] __asm__("s_08303b7c");
extern const char str_srfCodecHex[] __asm__("s_08303b84");
extern const char id_srfSize[] __asm__("s_082f5e74");
extern const char msg_srfAppend[] __asm__("s_08303b90");
extern const char msg_srfSend[] __asm__("s_08303bc0");

int RcssMsgSend_SwdlReadFile(struct RcssSrv *s, int *size)
{
    char dst[52];
    int ok = 1;
    void *gcf;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_srfNoServer);
        ok = 0;
    } else if (size == 0) {
        CDispatcher_SendError2Router(s->owner, msg_srfParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, id_srfSuffix);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_srfNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIdentFV(gcf, id_srfCodec, str_srfCodecHex) != 0
            || GCFStruct_AppendIntFV(gcf, id_srfSize, *size) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_srfAppend);
            ok = 0;
        } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_srfSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
