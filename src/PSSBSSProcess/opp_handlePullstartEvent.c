/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

extern const char BSS_OPP_PULLSTART[] __asm__("s_083796f0");
extern const char msg_create_failed[] __asm__("s_08379704");
extern const char key_handle[] __asm__("s_0837918c");
extern const char key_length[] __asm__("s_08379740");
extern const char msg_append_int_failed[] __asm__("s_08379748");
extern const char key_name[] __asm__("s_08379784");
extern const char msg_append_string_failed[] __asm__("s_0837978c");
extern const char msg_send_failed[] __asm__("s_083797cc");

void opp_handlePullstartEvent(struct bssopp_inst *inst, struct bssopp_pull *pull) __asm__("FUN_081c59e0");

static inline void opp_pullstart(struct bssopp_inst *inst, struct bssopp_pull *pull)
{
    struct bssopp *m;
    void *ev;
    const char *name;
    int len;
    int fail;

    ev = 0;
    m = inst->module;
    name = pull->name;
    len = pull->len;
    fail = 0;
    if (GCFStruct_CreateEvnt(inst->dest, BSS_OPP_PULLSTART, &ev) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_create_failed);
    } else {
        if (GCFStruct_AppendIntFV(ev, key_handle, inst->id) != 0 || GCFStruct_AppendIntFV(ev, key_length, len) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_append_int_failed);
            fail = 1;
        } else if (GCFStruct_AppendStringFV(ev, key_name, name) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_append_string_failed);
            fail = 1;
        } else {
            inst->order = 1;
            if (CDispatcher_SendGCFStruct2Router(m->owner, ev) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_send_failed);
                fail = 1;
            }
        }
        if (fail)
            GCFStruct_FreeGCFStruct(ev);
        ev = 0;
    }
    internStarRec_PAL_free(pull->name);
    pull->name = 0;
    pull->len = 0;
    internStarRec_PAL_free(pull);
}

void opp_handlePullstartEvent(struct bssopp_inst *inst, struct bssopp_pull *pull)
{
    if (pull->type != 6)
        return;
    opp_pullstart(inst, pull);
}
