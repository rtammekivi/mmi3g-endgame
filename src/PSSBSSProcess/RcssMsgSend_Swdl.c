/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *RemoteCtrl_GetGcfStruct(struct RcssSrv *s, const char *name) __asm__("FUN_080fd19c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_Swdl(struct RcssSrv *s, int *mode) __asm__("FUN_08114364");

extern const char msg_swNoServer[] __asm__("s_083036f4");
extern const char msg_swParam[] __asm__("s_08303724");
extern const char id_swRcCtrl[] __asm__("s_08303748");
extern const char id_swSuffix[] __asm__("s_08303750");
extern const char msg_swNoGcf[] __asm__("s_0830375c");
extern const char id_swMode[] __asm__("s_082f74f8");
extern const char id_swInstance[] __asm__("s_08303780");
extern const char msg_swAppend[] __asm__("s_0830378c");
extern const char msg_swSend[] __asm__("s_083037b4");

int RcssMsgSend_Swdl(struct RcssSrv *s, int *mode)
{
    char dst[52];
    int ok = 1;
    void *gcf;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_swNoServer);
        ok = 0;
    } else if (mode == 0) {
        CDispatcher_SendError2Router(s->owner, msg_swParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, id_swRcCtrl);
    StarRec_PAL_strcat(dst, id_swSuffix);
    gcf = RemoteCtrl_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_swNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_swMode, *mode) != 0
            || GCFStruct_AppendStringFV(gcf, id_swInstance, s->instance) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_swAppend);
            ok = 0;
        }
        if (ok != 0 && RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_swSend);
            ok = 0;
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
