/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_svc {
    int f0;
    void *router;
};

struct MCtrl {
    void *owner;
    struct MCtrl_svc *svc;
    char pad8[0x18 - 8];
    void *sysCallMgr;
};

struct A2dpInitialize_req {
    void *owner;
};

struct A2dpInitialize_resp {
    void *owner;
    int result;
    int reason;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int MCtrl_GetBssA2dpResultID(const char *s, int *out) __asm__("FUN_081fb850");
int MCtrl_GetBssA2dpReasonID(const char *s, int *out) __asm__("FUN_081fb86c");
int sMCtrl_BssA2dpInitialize_callDataComposeFunc(void *gcf, struct A2dpInitialize_req *req) __asm__("FUN_0822cb24");
int sMCtrl_BssA2dpInitialize_respDataDecompFunc(void *gcf, struct A2dpInitialize_resp *resp) __asm__("FUN_0822cb60");
int MCtrl_BssA2dpInitialize_Call(struct MCtrl *m) __asm__("FUN_0822ca38");

extern const char str_name[] __asm__("s_08395b18");
extern const char msg_initFailed[] __asm__("s_08395b2c");
extern const char msg_callFailed[] __asm__("s_08395b84");
extern const char msg_timeout[] __asm__("s_08395bcc");
extern const char msg_sendFailed[] __asm__("s_08395c18");
extern const char msg_composeBadGcf[] __asm__("s_08395c60");
extern const char msg_decompBadGcf[] __asm__("s_08395cb8");
extern const char id_result[] __asm__("s_08392d70");
extern const char msg_resultFailed[] __asm__("s_08395d0c");
extern const char msg_resultIdFailed[] __asm__("s_08395d74");
extern const char id_reason[] __asm__("s_08392e3c");
extern const char msg_reasonFailed[] __asm__("s_08395dd4");
extern const char msg_reasonIdFailed[] __asm__("s_08395e38");

int MCtrl_BssA2dpInitialize_Call(struct MCtrl *m)
{
    int ret = 1;
    struct A2dpInitialize_resp resp;
    struct SysCallResp sc = {0};
    struct A2dpInitialize_req req;

    if (m != 0) {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        req.owner = m->owner;
        resp.owner = m->owner;
        resp.result = ret;
        resp.reason = 0;
        if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_name, &req,
                                           sMCtrl_BssA2dpInitialize_callDataComposeFunc, &resp,
                                           sMCtrl_BssA2dpInitialize_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            switch (SysCallMgr_Send(m->sysCallMgr, &sc, 60)) {
            case 0:
                if (resp.result != 0)
                    CDispatcher_SendError2Router(m->owner, msg_callFailed);
                else
                    ret = 0;
                break;
            case 4:
                CDispatcher_SendError2Router(m->owner, msg_timeout);
                break;
            default:
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}

int sMCtrl_BssA2dpInitialize_callDataComposeFunc(void *gcf, struct A2dpInitialize_req *req)
{
    int ret = 0;

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    }
    return ret;
}

int sMCtrl_BssA2dpInitialize_respDataDecompFunc(void *gcf, struct A2dpInitialize_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    const char *reason = 0;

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
    return ret;
}
