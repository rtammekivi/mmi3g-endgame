/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char msg_resp_header_failed[] __asm__("s_083830f8");
extern const char msg_no_free_instance[] __asm__("s_08383404");
extern const char key_error[] __asm__("s_08382d0c");
extern const char BSS_DUN_ERROR_DEFAULT[] __asm__("s_08382db0");
extern const char msg_error_reply_failed[] __asm__("s_083833c0");
extern const char key_handle[] __asm__("s_0838305c");
extern const char key_rx_size[] __asm__("s_08383414");
extern const char msg_append_rx_size[] __asm__("s_08383420");
extern const char key_tx_size[] __asm__("s_08383448");
extern const char msg_append_handle[] __asm__("s_08383168");
extern const char msg_busy_opening[] __asm__("s_08383454");
extern const char dun_device[] __asm__("s_08383468");
extern const char msg_open_failed[] __asm__("s_0838347c");
extern const char msg_resp_failed[] __asm__("s_08383188");

int callDunOpenCb(struct dun_module *self, int *req) __asm__("FUN_081d1f08");

int callDunOpenCb(struct dun_module *self, int *req)
{
    struct dun *d = 0;
    int fail = 1;
    void *resp = 0;
    int timer;
    void *pending;

    bss_lock();
    d = dun_GetInstance(8, self, req);
    if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        dun_SendError(self->owner, msg_resp_header_failed);
    } else if (d == 0) {
        dun_SendError(self->owner, msg_no_free_instance);
        if (dun_sendGCFResp((void **)self, resp, key_error, BSS_DUN_ERROR_DEFAULT) != 0)
            dun_SendError(self->owner, msg_error_reply_failed);
    } else if (GCFStruct_AppendIntFV(resp, key_handle, d->id) != 0) {
        dun_SendError(self->owner, msg_append_handle);
    } else if (GCFStruct_AppendIntFV(resp, key_rx_size, 500) != 0) {
        dun_SendError(self->owner, msg_append_rx_size);
    } else if (GCFStruct_AppendIntFV(resp, key_tx_size, 500) != 0) {
        dun_SendError(self->owner, msg_append_handle);
    } else if (dun_SetSlot(d, resp, 2) != 0) {
        dun_SendError(self->owner, msg_busy_opening);
    } else if ((d->io = dun_Open(dun_device, d)) == 0) {
        dun_SendError(self->owner, msg_open_failed);
    } else {
        fail = 0;
        dun_SetName(d, *(const char **)req[3]);
        StarRec_PAL_TimerStart(dun_timer, 500, dun_ConnectFailed, d, &timer);
    }
    if (fail != 0 && d != 0) {
        pending = d->slots[2];
        if (dun_sendGCFResp(d->owner, pending, key_error, BSS_DUN_ERROR_DEFAULT) != 0) {
            dun_SendError(*d->owner, msg_resp_failed);
            GCFStruct_FreeGCFStruct(pending);
        }
        d->slots[2] = 0;
        d->state = 0;
        dun_Disconnect(d);
    }
    bss_unlock();
    return fail;
}
