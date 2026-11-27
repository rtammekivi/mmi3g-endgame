/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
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

struct BssDunGWAccept_req {
    void *owner;
    void *pAddress;
};

struct BssDunGWAccept_resp {
    void *owner;
    int error;
    int handle;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PCtrl_GetBssDunResultID(const char *s, int *out) __asm__("FUN_0814980c");
int sPCtrl_BssDunGWAccept_callDataComposeFunc(void *gcf, struct BssDunGWAccept_req *req) __asm__("FUN_08148898");
int sPCtrl_BssDunGWAccept_respDataDecompFunc(void *gcf, struct BssDunGWAccept_resp *resp) __asm__("FUN_08148900");
int PCtrl_BssDunGWAccept_Call(struct PCtrl *m, char *pAddress, int *pSvcHandle) __asm__("FUN_08148780");

extern const char msg_badAddress[] __asm__("s_083408b4");
extern const char msg_badSvcHandle[] __asm__("s_083408f0");
extern const char str_dunGWAccept[] __asm__("s_08340930");
extern const char msg_initFailed[] __asm__("s_08340944");
extern const char msg_callFailed[] __asm__("s_08340998");
extern const char msg_timeout[] __asm__("s_083409dc");
extern const char msg_sendFailed[] __asm__("s_08340a20");
extern const char msg_badGcf[] __asm__("s_08340a68");
extern const char id_address[] __asm__("s_0833aed8");
extern const char msg_appendFailed[] __asm__("s_08340abc");
extern const char msg_decompBadGcf[] __asm__("s_08340b24");
extern const char id_error[] __asm__("s_0833a9b4");
extern const char msg_errorFailed[] __asm__("s_08340b74");
extern const char msg_resultIdFailed[] __asm__("s_08340bd8");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char msg_handleFailed[] __asm__("s_08340c34");

int PCtrl_BssDunGWAccept_Call(struct PCtrl *m, char *pAddress, int *pSvcHandle)
{
    struct BssDunGWAccept_resp resp;
    struct SysCallResp sc;
    struct BssDunGWAccept_req req;
    int ret = 1;

    memset(&sc, 0, sizeof(sc));
    if (m != 0) {
        if (pAddress == 0)
            CDispatcher_SendError2Router(m->owner, msg_badAddress);
        else if (pSvcHandle == 0)
            CDispatcher_SendError2Router(m->owner, msg_badSvcHandle);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.pAddress = pAddress;
            req.owner = m->owner;
            resp.owner = m->owner;
            resp.handle = -1;
            resp.error = 2;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_dunGWAccept, &req,
                                               sPCtrl_BssDunGWAccept_callDataComposeFunc, &resp,
                                               sPCtrl_BssDunGWAccept_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 60)) {
                case 0:
                    if (resp.error != 0)
                        CDispatcher_SendError2Router(m->owner, msg_callFailed);
                    else {
                        *pSvcHandle = resp.handle;
                        ret = 0;
                    }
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

int sPCtrl_BssDunGWAccept_callDataComposeFunc(void *gcf, struct BssDunGWAccept_req *req)
{
    register int ret asm ("r8") = 0;

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_badGcf);
    } else if (GCFStruct_AppendStringFV(gcf, id_address, req->pAddress) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_appendFailed);
    }
    return ret;
}

int sPCtrl_BssDunGWAccept_respDataDecompFunc(void *gcf, struct BssDunGWAccept_resp *resp)
{
    int busy;
    int ret = 0;
    const char *ident;
    int *handle;

    ident = 0;
    handle = 0;
    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_decompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_errorFailed);
    } else if (PCtrl_GetBssDunResultID(ident, &resp->error) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    } else if (resp->error == 0) {
        if (GCFStruct_GetInteger(gcf, id_handle, &handle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_handleFailed);
        } else {
            resp->handle = *handle;
            asm volatile ("" : : "r" (busy));
        }
    }
    return ret;
}
