/* asmtree-cflags: -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "pss.h"

extern const char msg_invalid_instance[] __asm__("s_08381800");
extern const char msg_io_write_failed[] __asm__("s_0838182c");
extern const char msg_resp_header_failed[] __asm__("s_083817c0");

struct msg {
    int type;
    void *resp;
    int pad[7];
};

int callAvrcpDisconnectCb(struct avrcp *self, void *req) __asm__("FUN_081cf2c8");

int callAvrcpDisconnectCb(struct avrcp *self, void *req)
{
    _Bool fail = 0;
    struct msg msg;
    const char *reason = 0;
    const char *error = 0;
    int ret = 0;
    int *handle = 0;
    void *resp = 0;
    struct avrcp_stream *s;

    bss_lock();
    if (avrcp_CheckInstance(self, req) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        avrcp_SendError(self, msg_resp_header_failed);
        ret = 1;
    } else if (bss_stack_state() != 2) {
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_STACK_NOT_INITALIZED;
        fail = 1;
    } else if (avrcp_GcfHeaderCheckHandle(req, self, &handle) != 0) {
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_HANDLE;
        fail = 1;
    } else if (!(s = &self->streams[*handle - 1])->active) {
        avrcp_SendError(self, msg_invalid_instance);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_HANDLE;
        fail = 1;
    } else {
        msg.type = 3;
        msg.resp = resp;
        fail = 0;
        StarRec_LL_addFirst(s->pending, resp);
        if (_io_write(s->io, &msg, 0) < 0) {
            CDispatcher_SendInfo2Router(*s->owner, msg_io_write_failed);
            StarRec_LL_removeFirst(s->pending);
            fail = 1;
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
