/* asmtree-cflags: -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "pss.h"

extern const char BSS_AVRCP_MEDIA_ERROR[] __asm__("s_08380aa8");
extern const char key_playStatus[] __asm__("s_08380a9c");
extern const char msg_append_failed[] __asm__("s_08380ac0");
extern const char msg_invalid_instance[] __asm__("s_08380a40");
extern const char msg_io_write_failed[] __asm__("s_08380a6c");
extern const char msg_resp_header_failed[] __asm__("s_08380a00");

struct msg {
    int type;
    void *resp;
    int pad[7];
};

int callAvrcpGetPlayStatus(struct avrcp *self, void *req) __asm__("FUN_081ce09c");

int callAvrcpGetPlayStatus(struct avrcp *self, void *req)
{
    _Bool fail = 1;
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
    } else if (!(s = &self->streams[*handle - 1])->active) {
        avrcp_SendError(self, msg_invalid_instance);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INSTANCE_NOT_USED;
    } else {
        msg.type = 12;
        msg.resp = resp;
        StarRec_LL_addFirst(s->pending, resp);
        if (_io_write(s->io, &msg, 0) < 0) {
            CDispatcher_SendInfo2Router(*s->owner, msg_io_write_failed);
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
        if (GCFStruct_AppendIdentFV(resp, key_playStatus, BSS_AVRCP_MEDIA_ERROR) != 0) {
            avrcp_SendError(self, msg_append_failed);
        } else {
            ret = 0;
            if (avrcp_SendErrorResponse(self, resp, error, reason) != 0) {
                ret = 1;
                GCFStruct_FreeGCFStruct(resp);
            }
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
