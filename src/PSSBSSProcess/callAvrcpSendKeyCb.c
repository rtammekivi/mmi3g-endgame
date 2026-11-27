/* asmtree-cflags: -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "pss.h"

#define key_key ((const char *)0x083816fc)
extern const char msg_parse_key_failed[] __asm__("s_08381700");
extern const char key_action[] __asm__("s_08381730");
extern const char msg_parse_action_failed[] __asm__("s_08381738");
extern const char msg_invalid_instance[] __asm__("s_0838176c");
extern const char msg_io_write_failed[] __asm__("s_08381794");
extern const char msg_resp_header_failed[] __asm__("s_083816c0");

struct msg {
    int type;
    void *resp;
    void *key;
    void *action;
    int pad[5];
};

int callAvrcpSendKeyCb(struct avrcp *self, void *req) __asm__("FUN_081cf0e0");

int callAvrcpSendKeyCb(struct avrcp *self, void *req)
{
    _Bool fail = 1;
    struct msg msg;
    const char *error = 0;
    int ret = 0;
    const char *reason = 0;
    void *key;
    void *action;
    int *handle;
    void *resp = 0;
    struct avrcp_stream *s;

    key = 0;
    action = 0;
    handle = 0;
    bss_lock();
    if (avrcp_CheckInstance(self, req) != 0) {
        ret = 1;
        fail = 0;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        avrcp_SendError(self, msg_resp_header_failed);
        ret = 1;
        fail = 0;
    } else if (bss_stack_state() != 2) {
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_STACK_NOT_INITALIZED;
    } else if (avrcp_GcfHeaderCheckHandle(req, self, &handle) != 0) {
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_HANDLE;
    } else if (GCFStruct_GetIdentifier(req, key_key, &key) != 0) {
        avrcp_SendError(self, msg_parse_key_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (GCFStruct_GetIdentifier(req, key_action, &action) != 0) {
        avrcp_SendError(self, msg_parse_action_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (!(s = &self->streams[*handle - 1])->active) {
        avrcp_SendError(self, msg_invalid_instance);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INSTANCE_NOT_USED;
    } else {
        msg.type = 4;
        msg.action = action;
        msg.key = key;
        msg.resp = resp;
        StarRec_LL_addFirst(s->pending, resp);
        if (_io_write(s->io, &msg, 0) < 0) {
            avrcp_SendError((struct avrcp *)s->owner, msg_io_write_failed);
            StarRec_LL_removeFirst(s->pending);
            error = BSS_AVRCP_ERROR;
            reason = BSS_AVRCP_REASON_INTERNAL_ERROR;
        } else {
            fail = 0;
        }
    }
    if (resp != 0 && fail == 1) {
        if (!error)
            error = BSS_AVRCP_ERROR;
        if (!reason)
            reason = BSS_AVRCP_REASON_DEFAULT;
        ret = 0;
        if (avrcp_SendErrorResponse(self, resp, error, reason) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
