/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-crossjumping */
#include "bssopp.h"

extern const char msg_resp_header_failed[] __asm__("s_083795fc");
extern const char BSS_OPP_ERROR_DEFAULT[] __asm__("s_08378ff8");
extern const char msg_not_opened[] __asm__("s_08379630");
extern const char BSS_OPP_OK[] __asm__("s_08379180");
extern const char key_handle[] __asm__("s_0837918c");
extern const char key_result[] __asm__("s_08378ff0");
extern const char msg_append_failed[] __asm__("s_08379658");
extern const char msg_send_failed[] __asm__("s_0837968c");
extern const char msg_reset_failed[] __asm__("s_083796c8");

int callOppCloseCb(struct bssopp *self, void *req)
{
    int ret = 0;
    int *handle = 0;
    void *resp = 0;
    const char *result;
    struct bssopp_inst *inst;
    int err;

    bss_lock();
    if (opp_CheckInstance(self, req) != 0 || opp_checkGcfHeaderContent(req, self, &handle) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_resp_header_failed);
    } else {
        result = BSS_OPP_ERROR_DEFAULT;
        if (self->instances[*handle - 1].io == 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_not_opened);
        }
        if (ret == 0)
            result = BSS_OPP_OK;
        if (GCFStruct_AppendIntFV(resp, key_handle, *handle) != 0 || GCFStruct_AppendIdentFV(resp, key_result, result) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_append_failed);
        } else if ((err = CDispatcher_SendGCFStruct2Router(self->owner, resp)) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_send_failed);
            GCFStruct_FreeGCFStruct(resp);
        } else {
            inst = &self->instances[*handle - 1];
            if (inst == 0) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_reset_failed);
            } else if (inst->state == 1) {
                inst->state = err;
                if (MsgQueue_Reset(inst->queue) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(self->owner, msg_reset_failed);
                }
                if (inst->pending == 1) {
                    inst->pending = err;
                    GCFStruct_FreeGCFStruct(inst->calls[4]);
                }
                internStarRec_PAL_free(inst->dest);
                _io_close(inst->io);
                inst->io = 0;
            }
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
