/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct A2dpReopenAccept_req {
    void *owner;
    int handle;
};

struct A2dpReopenAccept_resp {
    void *owner;
    int result;
    int reason;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int MCtrl_GetBssA2dpResultID(const char *s, int *out) __asm__("FUN_081fb850");
int MCtrl_GetBssA2dpReasonID(const char *s, int *out) __asm__("FUN_081fb86c");
int sMCtrl_BssA2dpReopenAccept_callDataComposeFunc(void *gcf, struct A2dpReopenAccept_req *req) __asm__("FUN_0822c6b0");
int sMCtrl_BssA2dpReopenAccept_respDataDecompFunc(void *gcf, struct A2dpReopenAccept_resp *resp) __asm__("FUN_0822c718");

extern const char msg_composeBadGcf[] __asm__("s_0839503c");
extern const char id_handle[] __asm__("s_08392f04");
extern const char msg_handleFailed[] __asm__("s_08395098");
extern const char msg_decompBadGcf[] __asm__("s_08395104");
extern const char id_result[] __asm__("s_08392d70");
extern const char msg_resultFailed[] __asm__("s_0839515c");
extern const char msg_resultIdFailed[] __asm__("s_083951c4");
extern const char id_reason[] __asm__("s_08392e3c");
extern const char msg_reasonFailed[] __asm__("s_08395228");
extern const char msg_reasonIdFailed[] __asm__("s_0839528c");

int sMCtrl_BssA2dpReopenAccept_callDataComposeFunc(void *gcf, struct A2dpReopenAccept_req *req)
{
    register int ret asm ("r8") = 0;

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_handleFailed);
    }
    return ret;
}

int sMCtrl_BssA2dpReopenAccept_respDataDecompFunc(void *gcf, struct A2dpReopenAccept_resp *resp)
{
    int ret = 0;
    int busy;
    const char *ident = 0;
    const char *reason = 0;

    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_decompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultFailed);
    } else if (MCtrl_GetBssA2dpResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    } else if (GCFStruct_GetString(gcf, id_reason, &reason) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_reasonFailed);
    } else if (MCtrl_GetBssA2dpReasonID(reason, &resp->reason) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_reasonIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
