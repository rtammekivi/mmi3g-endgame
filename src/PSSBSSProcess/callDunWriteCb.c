/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char msg_resp_header_failed[] __asm__("s_083830f8");
extern const char msg_write_failed[] __asm__("s_083833b0");
extern const char key_error[] __asm__("s_08382d0c");
extern const char BSS_DUN_ERROR_DEFAULT[] __asm__("s_08382db0");
extern const char msg_error_reply_failed[] __asm__("s_083833c0");

int callDunWriteCb(struct dun_module *self, int *req) __asm__("FUN_081d1d1c");

int callDunWriteCb(struct dun_module *self, int *req)
{
    struct dun *d;
    int ret = 0;
    int len = 0;
    char *buf = 0;
    void *resp = 0;

    bss_lock();
    d = dun_GetInstance(5, self, req);
    if (d != 0)
        len = dun_Decode((struct dun_codec *)self, d->wcodec, (const char *)d->ch.answer, &buf);
    if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        dun_SendError(self->owner, msg_resp_header_failed);
    } else if (d == 0 || dun_SetSlot(d, resp, 6) != 0) {
        dun_SendError(self->owner, msg_write_failed);
        if (buf) {
            internStarRec_PAL_free(buf);
            buf = 0;
        }
        if (dun_sendGCFResp((void **)self, resp, key_error, BSS_DUN_ERROR_DEFAULT) != 0)
            dun_SendError(self->owner, msg_error_reply_failed);
    } else {
        d->ch.wbuf = buf;
        d->ch.wptr = buf;
        d->ch.wlen = len;
        dun_WriteEvent(d);
    }
    bss_unlock();
    return ret;
}
