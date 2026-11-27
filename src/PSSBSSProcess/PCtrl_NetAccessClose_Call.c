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

struct NetAccessClose_req {
    int handle;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int PCtrl_NetAccessResultToValue(const char *name, int *out) __asm__("FUN_08149780");
int sPCtrl_NetAccessClose_callDataComposeFunc(void *gcf, struct NetAccessClose_req *req) __asm__("FUN_0814754c");
int sPCtrl_NetAccessClose_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_08147588");
int PCtrl_NetAccessClose_Call(struct PCtrl *m, int *pSvcHandle) __asm__("FUN_08147480");

extern const char str_netAccessClose[] __asm__("s_0833ee20");
extern const char msg_initFailed[] __asm__("s_0833ee30");
extern const char msg_callFailed[] __asm__("s_0833ee84");
extern const char msg_timeout[] __asm__("s_0833eec8");
extern const char msg_sendFailed[] __asm__("s_0833ef0c");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char id_result[] __asm__("s_0833b794");

int PCtrl_NetAccessClose_Call(struct PCtrl *m, int *pSvcHandle)
{
    int ret = 1;
    struct SysCallResp sc;
    int resp;
    struct NetAccessClose_req req;

    memset(&sc, 0, sizeof(sc));
    if (m != 0) {
        req.handle = *pSvcHandle;
        resp = 4;
        if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_netAccessClose, &req,
                                           sPCtrl_NetAccessClose_callDataComposeFunc, &resp,
                                           sPCtrl_NetAccessClose_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
            case 0:
                if (resp == 0)
                    ret = 0;
                else
                    CDispatcher_SendError2Router(m->owner, msg_callFailed);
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

int sPCtrl_NetAccessClose_callDataComposeFunc(void *gcf, struct NetAccessClose_req *req)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0)
        ret = 1;
    return ret;
}

int sPCtrl_NetAccessClose_respDataDecompFunc(void *gcf, int *resp)
{
    int ret = 0;
    const char *result = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_result, &result) != 0
             || PCtrl_NetAccessResultToValue(result, resp) != 0)
        ret = 1;
    return ret;
}
