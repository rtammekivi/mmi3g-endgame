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

struct NetAccessOpen_req {
    void *pDevice;
};

struct NetAccessOpen_resp {
    int handle;
    int dlci;
    int maxRead;
    int maxWrite;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PCtrl_NetAccessResultToValue(const char *name, int *out) __asm__("FUN_08149780");
int sPCtrl_NetAccessOpen_callDataComposeFunc(void *gcf, struct NetAccessOpen_req *req) __asm__("FUN_08147370");
int sPCtrl_NetAccessOpen_respDataDecompFunc(void *gcf, struct NetAccessOpen_resp *resp) __asm__("FUN_081473ac");
int PCtrl_NetAccessOpen_Call(struct PCtrl *m, char *pDevice, int *pSvcHandle, int *pDlci, int *pMaxRead,
                             int *pMaxWrite) __asm__("FUN_08147250");

extern const char msg_badDevice[] __asm__("s_0833ec60");
extern const char msg_badSvcHandle[] __asm__("s_0833ec9c");
extern const char str_netAccessOpen[] __asm__("s_0833ecd8");
extern const char msg_initFailed[] __asm__("s_0833ece8");
extern const char msg_callFailed[] __asm__("s_0833ed3c");
extern const char msg_timeout[] __asm__("s_0833ed7c");
extern const char msg_sendFailed[] __asm__("s_0833edbc");
extern const char id_device[] __asm__("s_0833ee00");
extern const char id_result[] __asm__("s_0833b794");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char id_dlci[] __asm__("s_0833d68c");
extern const char id_maxRead[] __asm__("s_0833ee08");
extern const char id_maxWrite[] __asm__("s_0833ee14");

int PCtrl_NetAccessOpen_Call(struct PCtrl *m, char *pDevice, int *pSvcHandle, int *pDlci, int *pMaxRead,
                             int *pMaxWrite)
{
    int ret = 1;
    struct NetAccessOpen_resp resp;
    struct SysCallResp sc;
    struct NetAccessOpen_req req;

    memset(&sc, 0, sizeof(sc));
    if (m != 0) {
        if (pDevice == 0)
            CDispatcher_SendError2Router(m->owner, msg_badDevice);
        else if (pSvcHandle == 0)
            CDispatcher_SendError2Router(m->owner, msg_badSvcHandle);
        else {
            resp.handle = -1;
            resp.dlci = 0;
            resp.maxRead = -1;
            resp.maxWrite = -1;
            resp.result = 4;
            req.pDevice = pDevice;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_netAccessOpen, &req,
                                               sPCtrl_NetAccessOpen_callDataComposeFunc, &resp,
                                               sPCtrl_NetAccessOpen_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
                case 0:
                    if (resp.result == 0) {
                        *pSvcHandle = resp.handle;
                        *pDlci = resp.dlci;
                        *pMaxRead = resp.maxRead;
                        *pMaxWrite = resp.maxWrite;
                        ret = 0;
                    } else
                        CDispatcher_SendInfo2Router(m->owner, msg_callFailed);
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

int sPCtrl_NetAccessOpen_callDataComposeFunc(void *gcf, struct NetAccessOpen_req *req)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_device, req->pDevice) != 0)
        ret = 1;
    return ret;
}
