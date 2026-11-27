/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_SwdlFinishedEvent(struct RcssSrv *s, void *arg, int success) __asm__("FUN_081145e0");

extern const char msg_sfeNoServer[] __asm__("s_08303928");
extern const char msg_sfeParam[] __asm__("s_08303964");
extern const char ev_sfeFinished[] __asm__("s_08303998");
extern const char msg_sfeNoGcf[] __asm__("s_083039b0");
extern const char id_sfeResult[] __asm__("s_082f5b0c");
extern const char str_sfeOk[] __asm__("s_082f582c");
extern const char str_sfeAborted[] __asm__("s_082f583c");
extern const char msg_sfeAppend[] __asm__("s_083039e4");
extern const char msg_sfeSend[] __asm__("s_08303a1c");

int RcssMsgSend_SwdlFinishedEvent(struct RcssSrv *s, void *arg, int success)
{
    void *evt = 0;
    int ok = 1;
    int rc;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sfeNoServer);
        return 0;
    }
    if (arg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sfeParam);
        return 0;
    }
    if (GCFStruct_CreateEvnt(s->server, ev_sfeFinished, &evt) != 0 || evt == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sfeNoGcf);
        ok = 0;
    } else {
        if (success)
            rc = GCFStruct_AppendIdentFV(evt, id_sfeResult, str_sfeOk);
        else
            rc = GCFStruct_AppendIdentFV(evt, id_sfeResult, str_sfeAborted);
        if (rc != 0) {
            CDispatcher_SendError2Router(s->owner, msg_sfeAppend);
            ok = 0;
        }
    }
    if (ok == 0) {
        if (RemoteCtrl_SendGcfMsg(s, evt) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_sfeSend);
            ok = 0;
        }
    }
    if (ok == 0) {
        if (evt != 0)
            GCFStruct_FreeGCFStruct(evt);
        return 0;
    }
    return 3;
}
