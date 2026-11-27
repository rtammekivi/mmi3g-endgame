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

struct BssDunConnect_req {
    void *owner;
    void *pAddress;
};

struct BssDunConnect_resp {
    void *owner;
    int handle;
    int maxRead;
    int maxWrite;
    int error;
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
int sPCtrl_BssDunConnect_callDataComposeFunc(void *gcf, struct BssDunConnect_req *req) __asm__("FUN_08147e34");
int sPCtrl_BssDunConnect_respDataDecompFunc(void *gcf, struct BssDunConnect_resp *resp) __asm__("FUN_08147e9c");
int PCtrl_BssDunConnect_Call(struct PCtrl *m, char *pAddress, int *pSvcHandle, int *pMaxRead, int *pMaxWrite)
    __asm__("FUN_08147d04");

extern const char msg_badAddress[] __asm__("s_0833f984");
extern const char msg_badSvcHandle[] __asm__("s_0833f9c0");
extern const char str_dunConnect[] __asm__("s_0833f9fc");
extern const char msg_initFailed[] __asm__("s_0833fa0c");
extern const char msg_callFailed[] __asm__("s_0833fa60");
extern const char msg_timeout[] __asm__("s_0833faa0");
extern const char msg_sendFailed[] __asm__("s_0833fae4");
extern const char msg_badGcf[] __asm__("s_0833fb28");
extern const char msg_appendFailed[] __asm__("s_0833fb78");
extern const char id_address[] __asm__("s_0833aed8");

int PCtrl_BssDunConnect_Call(struct PCtrl *m, char *pAddress, int *pSvcHandle, int *pMaxRead, int *pMaxWrite)
{
    struct BssDunConnect_resp resp;
    struct SysCallResp sc;
    struct BssDunConnect_req req;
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
            req.owner = m->owner;
            req.pAddress = pAddress;
            resp.owner = m->owner;
            resp.handle = -1;
            resp.maxRead = -1;
            resp.maxWrite = -1;
            resp.error = 2;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_dunConnect, &req,
                                               sPCtrl_BssDunConnect_callDataComposeFunc, &resp,
                                               sPCtrl_BssDunConnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 90)) {
                case 0:
                    if (resp.error != 0)
                        CDispatcher_SendError2Router(m->owner, msg_callFailed);
                    else {
                        *pSvcHandle = resp.handle;
                        *pMaxRead = resp.maxRead;
                        *pMaxWrite = resp.maxWrite;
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

int sPCtrl_BssDunConnect_callDataComposeFunc(void *gcf, struct BssDunConnect_req *req)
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
