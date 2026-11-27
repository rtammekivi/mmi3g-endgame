/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char msg_resp_header_failed[] __asm__("s_083830f8");
extern const char msg_disconnect_failed[] __asm__("s_083833dc");
extern const char key_error[] __asm__("s_08382d0c");
extern const char BSS_DUN_ERROR_DEFAULT[] __asm__("s_08382db0");
extern const char msg_error_reply_failed[] __asm__("s_083833c0");
extern const char msg_write_failed[] __asm__("s_083833f0");

int callDunDisconnectCb(struct dun_module *self, int *req) __asm__("FUN_081d1e28");

int callDunDisconnectCb(struct dun_module *self, int *req)
{
    struct dun *d;
    int ret = 0;
    struct dun_msg msg;
    void *resp = 0;

    bss_lock();
    d = dun_GetInstance(0, self, req);
    if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        dun_SendError(self->owner, msg_resp_header_failed);
    } else if (d == 0 || dun_SetSlot(d, resp, 3) != 0) {
        dun_SendError(self->owner, msg_disconnect_failed);
        if (dun_sendGCFResp((void **)self, resp, key_error, BSS_DUN_ERROR_DEFAULT) != 0)
            dun_SendError(self->owner, msg_error_reply_failed);
    } else {
        msg.type = 2;
        if (_io_write(d->io, &msg, 0) < 0)
            dun_SendError(self->owner, msg_write_failed);
    }
    bss_unlock();
    return ret;
}
