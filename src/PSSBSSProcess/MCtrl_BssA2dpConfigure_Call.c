/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[0x114];
    char codecConf[0x40];
    char pad154[0x16c - 0x154];
    int a2dpHandle;
};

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

struct A2dpConfigure_req {
    void *owner;
    int handle;
    char codecConf[0x40];
};

struct A2dpConfigure_resp {
    void *owner;
    int result;
    int reason;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08048c40");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sMCtrl_BssA2dpConfigure_callDataComposeFunc(void *gcf, struct A2dpConfigure_req *req) __asm__("FUN_0822b928");
int sMCtrl_BssA2dpConfigure_respDataDecompFunc(void *gcf, struct A2dpConfigure_resp *resp) __asm__("FUN_0822b9bc");
int MCtrl_BssA2dpConfigure_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822b808");

extern const char msg_badInst[] __asm__("s_083931e0");
extern const char str_configure[] __asm__("s_08393220");
extern const char msg_initFailed[] __asm__("s_08393234");
extern const char msg_callFailed[] __asm__("s_0839328c");
extern const char msg_timeout[] __asm__("s_083932d4");
extern const char msg_sendFailed[] __asm__("s_0839331c");

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
extern const char msg_composeBadGcf[] __asm__("s_08393364");
extern const char id_handle[] __asm__("s_08392f04");
extern const char msg_handleFailed[] __asm__("s_083933bc");
extern const char id_feature[] __asm__("s_08393420");
extern const char msg_featureFailed[] __asm__("s_08393428");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int MCtrl_GetBssA2dpResultID(const char *s, int *out) __asm__("FUN_081fb850");
int MCtrl_GetBssA2dpReasonID(const char *s, int *out) __asm__("FUN_081fb86c");
extern const char msg_decompBadGcf[] __asm__("s_08393490");
extern const char id_result[] __asm__("s_08392d70");
extern const char msg_resultFailed[] __asm__("s_083934e4");
extern const char msg_resultIdFailed[] __asm__("s_08393548");
extern const char id_reason[] __asm__("s_08392e3c");
extern const char msg_reasonFailed[] __asm__("s_083935a8");
extern const char msg_reasonIdFailed[] __asm__("s_08393608");

int MCtrl_BssA2dpConfigure_Call(struct MCtrl *m, struct MCtrl_inst *inst)
{
    int ret = 1;
    struct A2dpConfigure_req req;
    struct A2dpConfigure_resp resp;
    struct SysCallResp sc = {0};

    if (m != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(m->owner, msg_badInst);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = m->owner;
            req.handle = inst->a2dpHandle;
            StarRec_PAL_memcpy(req.codecConf, inst->codecConf, sizeof(req.codecConf));
            resp.owner = m->owner;
            resp.result = ret;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_configure, &req,
                                               sMCtrl_BssA2dpConfigure_callDataComposeFunc, &resp,
                                               sMCtrl_BssA2dpConfigure_respDataDecompFunc) != 0)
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
    }
    return ret;
}

int sMCtrl_BssA2dpConfigure_callDataComposeFunc(void *gcf, struct A2dpConfigure_req *req)
{
    int ret = 0;
    int busy;

    asm ("" : "=r" (busy));

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_handleFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_feature, req->codecConf) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_featureFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}

int sMCtrl_BssA2dpConfigure_respDataDecompFunc(void *gcf, struct A2dpConfigure_resp *resp)
{
    int ret = 0;
    int busy;

    asm ("" : "=r" (busy));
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
    asm volatile ("" : : "r" (busy));
    return ret;
}
