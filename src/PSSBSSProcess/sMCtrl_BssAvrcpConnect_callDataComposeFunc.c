/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AvrcpConnect_req {
    void *owner;
    char *addr;
    int localChannelRole;
};

struct AvrcpConnect_resp {
    void *owner;
    int handle;
    int result;
    int reason;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int MCtrl_GetChannelRoleString(int role, const char **out) __asm__("FUN_081fb95c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int MCtrl_GetBssAvrcpResultID(const char *s, int *out) __asm__("FUN_081fb8ac");
int MCtrl_GetBssAvrcpReasonID(const char *s, int *out) __asm__("FUN_081fb8c8");
int sMCtrl_BssAvrcpConnect_callDataComposeFunc(void *gcf, struct AvrcpConnect_req *req) __asm__("FUN_0822d23c");
int sMCtrl_BssAvrcpConnect_respDataDecompFunc(void *gcf, struct AvrcpConnect_resp *resp) __asm__("FUN_0822d2f0");

extern const char msg_composeBadGcf[] __asm__("s_0839694c");
extern const char id_addr[] __asm__("s_08396448");
extern const char msg_addrFailed[] __asm__("s_083969a4");
extern const char msg_roleFailed[] __asm__("s_08396a08");
extern const char id_localChannelRole[] __asm__("s_08396514");
extern const char msg_localChannelRoleFailed[] __asm__("s_08396a68");
extern const char msg_decompBadGcf[] __asm__("s_08396ad8");
extern const char id_result[] __asm__("s_08392d70");
extern const char msg_resultFailed[] __asm__("s_08396b2c");
extern const char msg_resultIdFailed[] __asm__("s_08396b90");
extern const char id_reason[] __asm__("s_08392e3c");
extern const char msg_reasonFailed[] __asm__("s_08396bf0");
extern const char msg_reasonIdFailed[] __asm__("s_08396c50");
extern const char id_handle[] __asm__("s_08392f04");
extern const char msg_handleFailed[] __asm__("s_08396cb0");

int sMCtrl_BssAvrcpConnect_callDataComposeFunc(void *gcf, struct AvrcpConnect_req *req)
{
    int ret = 0;
    const char *role = 0;
    register int busy asm ("r11");

    asm ("" : "=r" (busy));

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    } else if (GCFStruct_AppendStringFV(gcf, id_addr, req->addr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_addrFailed);
    } else if (MCtrl_GetChannelRoleString(req->localChannelRole, &role) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_roleFailed);
    } else if (GCFStruct_AppendIdentFV(gcf, id_localChannelRole, role) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_localChannelRoleFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}

int sMCtrl_BssAvrcpConnect_respDataDecompFunc(void *gcf, struct AvrcpConnect_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    const char *reason;
    int *handle = 0;
    register int busy asm ("r11");

    asm ("" : "=r" (busy));
    reason = 0;

    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_decompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultFailed);
    } else if (MCtrl_GetBssAvrcpResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    } else if (GCFStruct_GetString(gcf, id_reason, &reason) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_reasonFailed);
    } else if (MCtrl_GetBssAvrcpReasonID(reason, &resp->reason) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_reasonIdFailed);
    } else if (({ asm volatile ("" : : "r" (busy)); resp->result; }) == 0) {
        if (GCFStruct_GetInteger(gcf, id_handle, &handle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_handleFailed);
        } else
            resp->handle = *handle;
    }
    return ret;
}
