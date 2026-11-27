/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int RcssMsgSend_SwdlVersion(struct RcssSrv *s, void *gcf, struct SwdlVersion *v) __asm__("FUN_08113610");
int RcssMsgSend_SwdlVersionEvent(struct RcssSrv *s, struct SwdlVersion *v) __asm__("FUN_08114558");

extern const char msg_sveNoServer[] __asm__("s_08303878");
extern const char msg_sveParam[] __asm__("s_083038b4");
extern const char ev_sveVersion[] __asm__("s_083038e8");
extern const char msg_sveNoGcf[] __asm__("s_083038f8");

int RcssMsgSend_SwdlVersionEvent(struct RcssSrv *s, struct SwdlVersion *v)
{
    void *evt = 0;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sveNoServer);
        return 0;
    }
    if (v == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sveParam);
        return 0;
    }
    if (GCFStruct_CreateEvnt(s->server, ev_sveVersion, &evt) == 0 && evt != 0)
        return RcssMsgSend_SwdlVersion(s, evt, v);
    CDispatcher_SendError2Router(s->owner, msg_sveNoGcf);
    return 0;
}
