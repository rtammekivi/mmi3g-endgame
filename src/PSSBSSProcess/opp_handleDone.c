/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

extern const char key_data[] __asm__("s_08379900");
extern const char empty_data[] __asm__("d_08378d58");
extern const char key_order[] __asm__("s_08379908");
extern const char msg_append_failed[] __asm__("s_08379910");
extern const char key_error[] __asm__("s_0837994c");
extern const char READ_ERROR_NONE[] __asm__("s_08379954");
extern const char msg_send_failed[] __asm__("s_08379964");
extern const char STATUS_OK[] __asm__("s_0837999c");
extern const char STATUS_ABORTED[] __asm__("s_083799bc");

void opp_handlePullcompleteEvent(struct bssopp_inst *inst, const char *status);

int opp_handleDone(struct bssopp_inst *inst) __asm__("FUN_081c5bac");

int opp_handleDone(struct bssopp_inst *inst)
{
    int ret = 0;
    struct bssopp *m;
    void *resp;

    resp = inst->calls[4];
    m = inst->module;
    if (GCFStruct_AppendStringFV(resp, key_data, empty_data) != 0
        || GCFStruct_AppendIntFV(resp, key_order, inst->order) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_append_failed);
        ret = 1;
    } else if (opp_sendGCFResp(&m->owner, resp, key_error, READ_ERROR_NONE) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_send_failed);
        ret = 1;
    }
    if (ret)
        GCFStruct_FreeGCFStruct(resp);
    inst->calls[4] = 0;
    inst->pending = 0;
    if (inst->pullState != 8)
        opp_handlePullcompleteEvent(inst, STATUS_OK);
    else
        opp_handlePullcompleteEvent(inst, STATUS_ABORTED);
    return ret;
}
