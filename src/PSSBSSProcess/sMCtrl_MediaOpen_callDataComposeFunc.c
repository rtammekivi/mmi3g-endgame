/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaOpen_req {
    void *owner;
    int stream_handle;
    int rc_handle;
    int mediaType;
    char *device;
    int codecType;
    int output;
};

struct MediaOpen_resp {
    void *owner;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int MCtrl_GetMediaTypeString(int type, const char **out) __asm__("FUN_081fb924");
int MCtrl_GetOutputTypeString(int type, const char **out) __asm__("FUN_081fba74");
int MCtrl_GetMediaResultID(const char *s, int *out) __asm__("FUN_081fb834");
int sMCtrl_MediaOpen_callDataComposeFunc(void *gcf, struct MediaOpen_req *req) __asm__("FUN_0822d7ec");
int sMCtrl_MediaOpen_respDataDecompFunc(void *gcf, struct MediaOpen_resp *resp) __asm__("FUN_0822d900");

extern const char msg_composeBadGcf[] __asm__("s_08397310");
extern const char msg_mediaTypeFailed[] __asm__("s_08397360");
extern const char id_stream_handle[] __asm__("s_083973bc");
extern const char msg_streamHandleFailed[] __asm__("s_083973cc");
extern const char id_rc_handle[] __asm__("s_08397430");
extern const char msg_rcHandleFailed[] __asm__("s_0839743c");
extern const char id_device[] __asm__("s_0839749c");
extern const char msg_deviceFailed[] __asm__("s_083974a4");
extern const char id_codecType[] __asm__("s_08392c40");
extern const char id_output[] __asm__("s_08393118");
extern const char msg_decompBadGcf[] __asm__("s_08397504");
extern const char id_result[] __asm__("s_08392d70");
extern const char msg_resultFailed[] __asm__("s_08397550");
extern const char msg_resultIdFailed[] __asm__("s_083975b0");

int sMCtrl_MediaOpen_callDataComposeFunc(void *gcf, struct MediaOpen_req *req)
{
    int ret = 0;
    const char *type = 0;
    const char *output = 0;
    int busy;

    asm ("" : "=r" (busy));
    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    } else if (MCtrl_GetMediaTypeString(req->mediaType, &type) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_mediaTypeFailed);
    } else if (GCFStruct_AppendIntFV(gcf, id_stream_handle, req->stream_handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_streamHandleFailed);
    } else if (GCFStruct_AppendIntFV(gcf, id_rc_handle, req->rc_handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_rcHandleFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_device, req->device) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_deviceFailed);
    } else if (GCFStruct_AppendIntFV(gcf, id_codecType, req->codecType) != 0)
        ret = 1;
    else if (MCtrl_GetOutputTypeString(req->output, &output) != 0)
        ret = 1;
    else if (({ int r_ = GCFStruct_AppendIdentFV(gcf, id_output, output); asm volatile ("" : : "r" (busy)); r_; }) != 0)
        ret = 1;
    return ret;
}

int sMCtrl_MediaOpen_respDataDecompFunc(void *gcf, struct MediaOpen_resp *resp)
{
    int ret = 0;
    int busy;
    const char *ident = 0;

    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_decompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultFailed);
    } else if (MCtrl_GetMediaResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
