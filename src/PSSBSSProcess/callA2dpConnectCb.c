/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

extern const char msg_resp_header_failed[] __asm__("s_0837d5dc");
extern const char key_remote_addr[] __asm__("s_0837d650");
extern const char msg_remote_addr[] __asm__("s_0837d65c");
extern const char key_stream_role[] __asm__("s_0837d694");
extern const char msg_stream_role[] __asm__("s_0837d6a4");
extern const char key_codec_type[] __asm__("s_0837d6e0");
extern const char msg_codec_type[] __asm__("s_0837d6ec");
extern const char key_audio_conf[] __asm__("s_0837d724");
extern const char msg_audio_conf[] __asm__("s_0837d730");
extern const char str_sink[] __asm__("s_0837f038");
extern const char str_source[] __asm__("s_0837f030");
extern const char BSS_A2DP_REASON_NOT_SUPPORTED_STREAM_ROLE[] __asm__("s_0837d768");
extern const char msg_unknown_role[] __asm__("s_0837d794");
extern const char BSS_A2DP_REASON_NO_RESOURCES[] __asm__("s_0837d7d8");
extern const char msg_io_write_failed[] __asm__("s_0837d7f8");
extern const char key_handle[] __asm__("s_0837d824");
extern const char msg_append_int[] __asm__("s_0837d82c");
extern const char key_remote_features[] __asm__("s_0837d864");
extern const char msg_append_string[] __asm__("s_0837d874");
extern const char key_content_protection[] __asm__("s_0837d8ac");
extern const char key_output[] __asm__("s_0837d8c0");
extern const char str_unknown[] __asm__("s_0837d8c8");
extern const char msg_append_ident[] __asm__("s_0837d8d0");
extern const char str_empty[] __asm__("d_0837f02c");

struct a2dp_stream *a2dp_AllocStream(struct a2dp *self, void *req, int source) __asm__("FUN_081cad14");

struct msg {
    int type;
    void *resp;
    const char *addr;
    int *codec;
    int source;
    const char *conf;
};

int callA2dpConnectCb(struct a2dp *self, void *req) __asm__("FUN_081caed4");

int callA2dpConnectCb(struct a2dp *self, void *req)
{
    int fail = 0;
    const char *reason = 0;
    const char *error = 0;
    int ret = 0;
    void *resp = 0;
    int *codec = 0;
    const char *conf = 0;
    const char *role = 0;
    const char *addr = 0;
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
    } else if (GCFStruct_GetInteger(req, key_codec_type, &codec) != 0) {
        a2dp_SendError(self, msg_codec_type);
    } else if (GCFStruct_GetString(req, key_audio_conf, &conf) != 0) {
        a2dp_SendError(self, msg_audio_conf);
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
            msg.type = 4;
            msg.resp = resp;
            msg.addr = addr;
            msg.codec = codec;
            msg.conf = conf;
            if (StarRec_PAL_strcmp(role, str_sink) == 0)
                msg.source = 0;
            else
                msg.source = 1;
            fail = 0;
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
        if (GCFStruct_AppendIntFV(resp, key_handle, 0) != 0)
            a2dp_SendError(self, msg_append_int);
        if (GCFStruct_AppendStringFV(resp, key_remote_features, str_empty) != 0)
            a2dp_SendError(self, msg_append_string);
        if (GCFStruct_AppendStringFV(resp, key_content_protection, str_empty) != 0)
            a2dp_SendError(self, msg_append_string);
        if (GCFStruct_AppendIdentFV(resp, key_output, str_unknown) != 0)
            a2dp_SendError(self, msg_append_ident);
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
