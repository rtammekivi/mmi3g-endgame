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

struct DunGWDisconnect_req {
    struct CDispatcher *owner;
    int handle;
};

struct DunGWDisconnect_resp {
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
int PCtrl_GetBssDunResultID(const char *s, int *out) __asm__("FUN_0814980c");
int sPCtrl_BssDunGWDisconnect_callDataComposeFunc(void *gcf, struct DunGWDisconnect_req *req) __asm__("FUN_08148ab8");
int sPCtrl_BssDunGWDisconnect_respDataDecompFunc(void *gcf, struct DunGWDisconnect_resp *resp) __asm__("FUN_08148b20");
int PCtrl_BssDunGWDisconnect_Call(struct PCtrl *p, int *pHandle) __asm__("FUN_081489c8");

extern const char str_dunGWDisconnect[] __asm__("s_08340c98");
extern const char msg_gdInitFailed[] __asm__("s_08340cb0");
extern const char msg_gdCallFailed[] __asm__("s_08340d08");
extern const char msg_gdTimeout[] __asm__("s_08340d54");
extern const char msg_gdSendFailed[] __asm__("s_08340da0");
extern const char msg_gdComposeBadGcf[] __asm__("s_08340dec");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char msg_gdHandleFailed[] __asm__("s_08340e44");
extern const char msg_gdDecompBadGcf[] __asm__("s_08340eac");
extern const char id_error[] __asm__("s_0833a9b4");
extern const char msg_gdErrorFailed[] __asm__("s_08340f00");
extern const char msg_hoResultIdFailed[] __asm__("s_0833aa1c");

int PCtrl_BssDunGWDisconnect_Call(struct PCtrl *p, int *pHandle)
{
    struct SysCallResp sc = {0};
    struct DunGWDisconnect_req req;
    struct DunGWDisconnect_resp resp;
    int ret = 1;

    if (p != 0) {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        req.owner = p->owner;
        req.handle = *pHandle;
        resp.owner = p->owner;
        resp.error = 2;
        if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, str_dunGWDisconnect, &req,
                                           sPCtrl_BssDunGWDisconnect_callDataComposeFunc, &resp,
                                           sPCtrl_BssDunGWDisconnect_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(p->owner, msg_gdInitFailed);
        else {
            switch (SysCallMgr_Send(p->sysCallMgr, &sc, 60)) {
            case 0:
                if (resp.error == 0)
                    ret = 0;
                else
                    CDispatcher_SendError2Router(p->owner, msg_gdCallFailed);
                break;
            case 4:
                CDispatcher_SendError2Router(p->owner, msg_gdTimeout);
                break;
            default:
                CDispatcher_SendError2Router(p->owner, msg_gdSendFailed);
            }
        }
    }
    return ret;
}

int sPCtrl_BssDunGWDisconnect_callDataComposeFunc(void *gcf, struct DunGWDisconnect_req *req)
{
    register int ret asm ("r8") = 0;

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_gdComposeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_gdHandleFailed);
    }
    return ret;
}

int sPCtrl_BssDunGWDisconnect_respDataDecompFunc(void *gcf, struct DunGWDisconnect_resp *resp)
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
        CDispatcher_SendError2Router(resp->owner, msg_gdDecompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_gdErrorFailed);
    } else if (PCtrl_GetBssDunResultID(ident, &resp->error) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_hoResultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
