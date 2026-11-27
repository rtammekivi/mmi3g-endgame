/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_Abort(struct RcssSrv *s, void *arg) __asm__("FUN_0810e7ec");

extern const char msg_abortNoServer[] __asm__("s_082fe638");
extern const char ev_bthsAbort[] __asm__("s_082fe668");
extern const char msg_abortNoGcf[] __asm__("s_082fe678");
extern const char msg_abortSend[] __asm__("s_082fe6a0");

int RcssMsgSend_Abort(struct RcssSrv *s, void *arg)
{
    void *evt = 0;
    int ok = 1;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_abortNoServer);
        return 0;
    }
    if (GCFStruct_CreateEvnt(s->server, ev_bthsAbort, &evt) != 0 || evt == 0) {
        CDispatcher_SendError2Router(s->owner, msg_abortNoGcf);
        ok = 0;
    } else if (RemoteCtrl_SendGcfMsg(s, evt) == 0) {
        GCFStruct_FreeGCFStruct(evt);
        CDispatcher_SendError2Router(s->owner, msg_abortSend);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    return 3;
}
