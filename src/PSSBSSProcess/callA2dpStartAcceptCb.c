/* asmtree-cflags: -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "pss.h"

extern const char key_audioConf[] __asm__("s_0837d724");
extern const char msg_invalid_instance[] __asm__("s_0837dfc8");
extern const char msg_io_write_failed[] __asm__("s_0837dff4");
extern const char msg_parse_failed[] __asm__("s_0837df84");
extern const char msg_resp_header_failed[] __asm__("s_0837df44");

struct msg {
    int type;
    void *resp;
    const char *audio_conf;
    int pad[3];
};

int callA2dpStartAcceptCb(struct a2dp *self, void *req) __asm__("FUN_081cbca8");

int callA2dpStartAcceptCb(struct a2dp *self, void *req)
{
    _Bool fail = 0;
    struct msg msg;
    const char *reason = 0;
    const char *error = 0;
    int ret = 0;
    int *handle = 0;
    const char *audio_conf = 0;
    void *resp = 0;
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
        fail = 1;
    } else if (a2dp_GcfHeaderCheckHandle(req, self, &handle) != 0) {
        error = BSS_A2DP_ERROR;
        reason = BSS_A2DP_REASON_INVALID_HANDLE;
        fail = 1;
    } else if (GCFStruct_GetString(req, key_audioConf, &audio_conf) != 0) {
        a2dp_SendError(self, msg_parse_failed);
    } else if (!(s = &self->streams[*handle - 1])->active) {
        a2dp_SendError(self, msg_invalid_instance);
        error = BSS_A2DP_ERROR;
        reason = BSS_A2DP_REASON_INVALID_HANDLE;
        fail = 1;
    } else {
        msg.type = 7;
        msg.audio_conf = audio_conf;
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
