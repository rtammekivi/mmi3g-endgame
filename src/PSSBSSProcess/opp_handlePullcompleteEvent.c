/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

extern const char BSS_OPP_PULLCOMPLETE[] __asm__("s_08379814");
extern const char msg_create_failed[] __asm__("s_0837982c");
extern const char key_handle[] __asm__("s_0837918c");
extern const char key_status[] __asm__("s_0837986c");
extern const char msg_append_failed[] __asm__("s_08379874");
extern const char msg_send_failed[] __asm__("s_083798b4");

void opp_handlePullcompleteEvent(struct bssopp_inst *inst, const char *status)
{
    struct bssopp *m = inst->module;
    void *ev = 0;
    int fail = 0;

    if (GCFStruct_CreateEvnt(inst->dest, BSS_OPP_PULLCOMPLETE, &ev) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_create_failed);
        return;
    }
    if (GCFStruct_AppendIntFV(ev, key_handle, inst->id) != 0 || GCFStruct_AppendIdentFV(ev, key_status, status) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_append_failed);
        fail = 1;
    } else if (CDispatcher_SendGCFStruct2Router(m->owner, ev) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_send_failed);
        fail = 1;
    }
    if (fail)
        GCFStruct_FreeGCFStruct(ev);
    ev = 0;
}
