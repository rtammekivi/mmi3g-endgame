/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char msg_resp_header_failed[] __asm__("s_0837c0d0");
extern const char BSS_FBUS_ERROR_DEFAULT[] __asm__("s_0837bb98");
extern const char msg_not_opened[] __asm__("s_0837c104");
extern const char msg_not_used[] __asm__("s_0837c128");
extern const char msg_close_failed[] __asm__("s_0837c14c");
extern const char BSS_FBUS_OK[] __asm__("s_0837c0c4");
extern const char msg_reset_failed[] __asm__("s_0837c170");
extern const char key_result[] __asm__("s_0837bb90");

int callFbusCloseCb(struct bssfbus *self, void *req) __asm__("FUN_081c9d7c");

int callFbusCloseCb(struct bssfbus *self, void *req)
{
    int ret = 0;
    const char *value = 0;
    int *handle = 0;
    void *resp = 0;
    struct bssfbus_inst *inst;

    bss_lock();
    if (fbus_CheckInstance(self, req) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        fbus_SendError(self, msg_resp_header_failed);
        ret = 1;
    } else if (fbus_checkGcfHeaderContent(req, self, &handle) != 0) {
        value = BSS_FBUS_ERROR_DEFAULT;
    } else {
        inst = &self->instances[*handle - 1];
        if (inst->io == 0) {
            fbus_SendError(self, msg_not_opened);
        } else if (inst->used == 0) {
            fbus_SendError(self, msg_not_used);
        } else if (_io_close(inst->io) != 0) {
            fbus_SendError(self, msg_close_failed);
        } else {
            inst->io = 0;
            inst->used = 0;
            internStarRec_PAL_free(inst->dest);
            value = BSS_FBUS_OK;
            if (MsgQueue_Reset(inst->queue) != 0)
                fbus_SendError(self, msg_reset_failed);
        }
    }
    if (resp != 0) {
        if (value == 0)
            value = BSS_FBUS_ERROR_DEFAULT;
        if (fbus_sendGCFResp(self, resp, key_result, value) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
