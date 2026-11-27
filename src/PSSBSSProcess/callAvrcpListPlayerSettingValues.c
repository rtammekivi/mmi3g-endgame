/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

extern const char msg_resp_header_failed[] __asm__("s_083812d0");
extern const char msg_invalid_instance[] __asm__("s_0838131c");
extern const char key_playerAttribId[] __asm__("s_08381354");
extern const char msg_parse_failed[] __asm__("s_08381364");
extern const char msg_io_write_failed[] __asm__("s_083813b8");

struct msg {
    int type;
    struct gcf *resp;
    union {
        int attr;
        int pad[7];
    } u;
};

int callAvrcpListPlayerSettingValues(struct avrcp *self, struct gcf *req) __asm__("FUN_081cea2c");

int callAvrcpListPlayerSettingValues(struct avrcp *self, struct gcf *req)
{
    int fail = 1;
    struct msg msg;
    const char *error = 0;
    int ret = 0;
    const char *reason = 0;
    void *resp = 0;
    int *handle = 0;
    int *attr = 0;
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
    } else if (avrcp_GcfHeaderCheckHandle((int *)req, self, &handle) != 0) {
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_HANDLE;
    } else if (!(s = &self->streams[*handle - 1])->active) {
        avrcp_SendError(self, msg_invalid_instance);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INSTANCE_NOT_USED;
    } else {
        msg.type = 8;
        msg.resp = resp;
        msg.u.attr = -1;
        if (GCFStruct_GetInteger((int *)req, key_playerAttribId, &attr) != 0) {
            avrcp_SendError(self, msg_parse_failed);
            error = BSS_AVRCP_ERROR;
            reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
        } else {
            msg.u.attr = *attr;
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
    __asm__ ("" : : "r" (self));
    bss_unlock();
    return ret;
}
