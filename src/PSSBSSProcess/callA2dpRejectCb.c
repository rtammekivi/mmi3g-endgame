/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

extern const char msg_resp_header_failed[] __asm__("s_0837dcec");
extern const char msg_remote_addr[] __asm__("s_0837dd28");
extern const char msg_stream_role[] __asm__("s_0837dd6c");
extern const char msg_unknown_role[] __asm__("s_0837dda4");
extern const char msg_io_write_failed[] __asm__("s_0837dde4");
extern const char key_remote_addr[] __asm__("s_0837d650");
extern const char key_stream_role[] __asm__("s_0837d694");
extern const char str_sink[] __asm__("s_0837f038");
extern const char str_source[] __asm__("s_0837f030");
extern const char BSS_A2DP_REASON_NOT_SUPPORTED_STREAM_ROLE[] __asm__("s_0837d768");
extern const char BSS_A2DP_REASON_NO_RESOURCES[] __asm__("s_0837d7d8");

struct a2dp_stream *a2dp_AllocStream(struct a2dp *self, void *req, int source) __asm__("FUN_081cad14");

struct msg {
    int type;
    struct gcf *resp;
    void *addr;
    int pad[3];
};

int callA2dpRejectCb(struct a2dp *self, void *req) __asm__("FUN_081cb7c8");

int callA2dpRejectCb(struct a2dp *self, void *req)
{
    int fail = 0;
    const char *reason = 0;
    const char *error = 0;
    int ret = 0;
    void *resp = 0;
    const char *addr = 0;
    const char *role = 0;
    struct msg msg;
    struct a2dp_stream *s;

    bss_lock();
    if (a2dp_CheckInstance(self, req) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        a2dp_SendError(self, msg_resp_header_failed);
        ret = 1;
    } else if (bss_stack_state() != 2) {
        error = BSS_A2DP_ERROR;
        reason = BSS_A2DP_REASON_STACK_NOT_INITALIZED;
    } else if (GCFStruct_GetString(req, key_remote_addr, &addr) != 0) {
        a2dp_SendError(self, msg_remote_addr);
    } else if (GCFStruct_GetIdentifier(req, key_stream_role, (void **)&role) != 0) {
        a2dp_SendError(self, msg_stream_role);
    }
    if (StarRec_PAL_strcmp(role, str_sink) != 0 && StarRec_PAL_strcmp(role, str_source) != 0) {
        fail = 1;
        error = BSS_A2DP_ERROR;
        reason = BSS_A2DP_REASON_NOT_SUPPORTED_STREAM_ROLE;
        a2dp_SendError(self, msg_unknown_role);
    } else {
        if (StarRec_PAL_strcmp(role, str_sink) == 0)
            s = a2dp_AllocStream(self, req, 0);
        else
            s = a2dp_AllocStream(self, req, 1);
        if (s == 0) {
            error = BSS_A2DP_ERROR;
            reason = BSS_A2DP_REASON_NO_RESOURCES;
            fail = 1;
        } else {
            msg.type = 1;
            fail = 0;
            msg.resp = resp;
            msg.addr = (void *)addr;
            StarRec_LL_addFirst(s->pending, resp);
            if (_io_write(s->io, &msg, 0) < 0) {
                fail = 1;
                CDispatcher_SendInfo2Router(*s->owner, msg_io_write_failed);
                StarRec_LL_removeFirst(s->pending);
                if (s->io) {
                    _io_close(s->io);
                    s->io = 0;
                    s->active = 0;
                }
            }
        }
    }
    if (resp != 0 && fail == 1) {
        if (!error)
            error = BSS_A2DP_ERROR;
        if (!reason)
            reason = BSS_A2DP_REASON_DEFAULT;
        ret = 0;
        if (a2dp_SendErrorResponse(self, resp, error, reason) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
