/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char msg_resp_header_failed[] __asm__("s_083830f8");
extern const char key_address[] __asm__("s_08383120");
extern const char msg_parsing_address[] __asm__("s_08383128");
extern const char msg_no_server_waiting[] __asm__("s_08383140");
extern const char msg_busy_accepting[] __asm__("s_08383158");
extern const char key_handle[] __asm__("s_0838305c");
extern const char msg_append_handle[] __asm__("s_08383168");
extern const char key_error[] __asm__("s_08382d0c");
extern const char BSS_DUN_ERROR_DEFAULT[] __asm__("s_08382db0");
extern const char msg_error_reply_failed[] __asm__("s_08383188");

int callDunAcceptCb(struct dun_module *self, struct dun_request *req) __asm__("FUN_081d1804");

int callDunAcceptCb(struct dun_module *self, struct dun_request *req)
{
    struct dun *d = 0;
    int fail = 1;
    void *resp = 0;
    const char *addr = 0;

    bss_lock();
    if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        dun_SendError(self->owner, msg_resp_header_failed);
    } else {
        if (GCFStruct_GetString(req, key_address, &addr) != 0) {
            dun_SendError(self->owner, msg_parsing_address);
        } else if ((d = dun_Connect(self, 1, (char *)addr)) == 0) {
            dun_SendError(self->owner, msg_no_server_waiting);
        } else if (dun_SetSlot(d, resp, 0) != 0) {
            dun_SendError(self->owner, msg_busy_accepting);
        } else {
            fail = 0;
            d->state = 1;
            dun_SetName(d, *req->sender);
        }
        if (GCFStruct_AppendIntFV(resp, key_handle, d->id) != 0)
            dun_SendError(self->owner, msg_append_handle);
        if (fail == 1) {
            dun_Disconnect(d);
            if (dun_sendGCFResp((void **)self, resp, key_error, BSS_DUN_ERROR_DEFAULT) != 0) {
                dun_SendError(*d->owner, msg_error_reply_failed);
                GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    bss_unlock();
    return fail;
}
