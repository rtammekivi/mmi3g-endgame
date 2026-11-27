/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct CDispatcher;

struct PCtrl_svc {
    int f0;
    void *router;
};

struct PCtrl {
    void *owner;
    struct PCtrl_svc *svc;
    char pad8[0x1c - 8];
    void *sysCallMgr;
};

struct HfpClose_req {
    struct CDispatcher *owner;
    int handle;
};

struct HfpClose_resp {
    struct CDispatcher *owner;
    int error;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_BssHfpError_fromStr(const char *s, void *out) __asm__("FUN_081495a4");
int sPCtrl_BssHfpClose_callDataComposeFunc(void *gcf, struct HfpClose_req *req) __asm__("FUN_0814417c");
int sPCtrl_BssHfpClose_respDataDecompFunc(void *gcf, struct HfpClose_resp *resp) __asm__("FUN_081441e4");
int PCtrl_BssHfpClose_Call(struct PCtrl *p, int *pHandle) __asm__("FUN_0814408c");

extern const char str_hfpClose[] __asm__("s_0833aad8");
extern const char msg_hcInitFailed[] __asm__("s_0833aae8");
extern const char msg_hcCallFailed[] __asm__("s_0833ab3c");
extern const char msg_hcTimeout[] __asm__("s_0833ab78");
extern const char msg_hcSendFailed[] __asm__("s_0833abb8");
extern const char msg_hcComposeBadGcf[] __asm__("s_0833abfc");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char msg_hcHandleFailed[] __asm__("s_0833ac4c");
extern const char msg_hcDecompBadGcf[] __asm__("s_0833acac");
extern const char id_error[] __asm__("s_0833a9b4");
extern const char msg_hcErrorFailed[] __asm__("s_0833acfc");
extern const char msg_hoResultIdFailed[] __asm__("s_0833aa1c");

int PCtrl_BssHfpClose_Call(struct PCtrl *p, int *pHandle)
{
    struct SysCallResp sc = {0};
    struct HfpClose_req req;
    struct HfpClose_resp resp;
    int ret = 1;

    if (p != 0) {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        req.owner = p->owner;
        req.handle = *pHandle;
        resp.owner = p->owner;
        resp.error = 4;
        if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, str_hfpClose, &req,
                                           sPCtrl_BssHfpClose_callDataComposeFunc, &resp,
                                           sPCtrl_BssHfpClose_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(p->owner, msg_hcInitFailed);
        else {
            switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
            case 0:
                if (resp.error == 0)
                    ret = 0;
                else
                    CDispatcher_SendError2Router(p->owner, msg_hcCallFailed);
                break;
            case 4:
                CDispatcher_SendError2Router(p->owner, msg_hcTimeout);
                break;
            default:
                CDispatcher_SendError2Router(p->owner, msg_hcSendFailed);
            }
        }
    }
    return ret;
}

int sPCtrl_BssHfpClose_callDataComposeFunc(void *gcf, struct HfpClose_req *req)
{
    register int ret asm ("r8") = 0;

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_hcComposeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_hcHandleFailed);
    }
    return ret;
}

int sPCtrl_BssHfpClose_respDataDecompFunc(void *gcf, struct HfpClose_resp *resp)
{
    int busy;
    const char *ident;
    int ret = 0;

    ident = 0;
    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_hcDecompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_hcErrorFailed);
    } else if (PCtrl_BssHfpError_fromStr(ident, &resp->error) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_hoResultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
