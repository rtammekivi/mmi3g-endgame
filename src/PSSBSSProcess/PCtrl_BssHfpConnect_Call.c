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

struct PCtrl_inst {
    char pad0[0x138];
    char address[18];
};

struct HfpConnect_req {
    struct CDispatcher *owner;
    char *address;
    int handle;
};

struct HfpConnect_resp {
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
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_BssHfpError_fromStr(const char *s, void *out) __asm__("FUN_081495a4");
int sPCtrl_BssHfpConnect_callDataComposeFunc(void *gcf, struct HfpConnect_req *req) __asm__("FUN_08144380");
int sPCtrl_BssHfpConnect_respDataDecompFunc(void *gcf, struct HfpConnect_resp *resp) __asm__("FUN_08144410");
int PCtrl_BssHfpConnect_Call(struct PCtrl *p, struct PCtrl_inst *pInstData, int *pHandle, int *pError) __asm__("FUN_08144274");

extern const char msg_hcnInst[] __asm__("s_0833ad5c");
extern const char str_hfpConnect[] __asm__("s_0833ad98");
extern const char msg_hcnInitFailed[] __asm__("s_0833ada8");
extern const char msg_hcnTimeout[] __asm__("s_0833adfc");
extern const char msg_hcnSendFailed[] __asm__("s_0833ae40");
extern const char msg_hcnComposeBadGcf[] __asm__("s_0833ae84");
extern const char id_address[] __asm__("s_0833aed8");
extern const char msg_hcnAddressFailed[] __asm__("s_0833aee0");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char msg_hcnHandleFailed[] __asm__("s_0833af44");
extern const char msg_hcnDecompBadGcf[] __asm__("s_0833afa4");
extern const char id_error[] __asm__("s_0833a9b4");
extern const char msg_hcnErrorFailed[] __asm__("s_0833aff4");
extern const char msg_hcnResultIdFailed[] __asm__("s_0833b054");

int PCtrl_BssHfpConnect_Call(struct PCtrl *p, struct PCtrl_inst *pInstData, int *pHandle, int *pError)
{
    int ret = 1;
    struct HfpConnect_req req;
    struct SysCallResp sc = {0};
    struct HfpConnect_resp resp;

    if (p != 0) {
        if (pInstData == 0)
            CDispatcher_SendError2Router(p->owner, msg_hcnInst);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = p->owner;
            req.handle = *pHandle;
            req.address = pInstData->address;
            resp.owner = p->owner;
            resp.error = 4;
            if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, str_hfpConnect, &req,
                                               sPCtrl_BssHfpConnect_callDataComposeFunc, &resp,
                                               sPCtrl_BssHfpConnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_hcnInitFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 90)) {
                case 0:
                    *pError = resp.error;
                    ret = 0;
                    break;
                case 4:
                    CDispatcher_SendError2Router(p->owner, msg_hcnTimeout);
                    break;
                default:
                    CDispatcher_SendError2Router(p->owner, msg_hcnSendFailed);
                }
            }
        }
    }
    return ret;
}

int sPCtrl_BssHfpConnect_callDataComposeFunc(void *gcf, struct HfpConnect_req *req)
{
    int busy;
    int ret = 0;

    asm ("" : "=r" (busy));
    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_hcnComposeBadGcf);
    } else if (GCFStruct_AppendStringFV(gcf, id_address, req->address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_hcnAddressFailed);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_hcnHandleFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}

int sPCtrl_BssHfpConnect_respDataDecompFunc(void *gcf, struct HfpConnect_resp *resp)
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
        CDispatcher_SendError2Router(resp->owner, msg_hcnDecompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_hcnErrorFailed);
    } else if (PCtrl_BssHfpError_fromStr(ident, &resp->error) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_hcnResultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
