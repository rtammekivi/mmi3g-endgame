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

struct HfpRemoteFeaturesGet_req {
    void *owner;
    int handle;
};

struct HfpRemoteFeaturesGet_resp {
    void *owner;
    int *pVersion;
    int *pData;
    void *pHfpResult;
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
int sPCtrl_BssHfpRemoteFeaturesGet_callDataComposeFunc(void *gcf, struct HfpRemoteFeaturesGet_req *req)
    __asm__("FUN_0814922c");
int sPCtrl_BssHfpRemoteFeaturesGet_respDataDecompFunc(void *gcf, struct HfpRemoteFeaturesGet_resp *resp)
    __asm__("FUN_08149294");
int PCtrl_BssHfpRemoteFeaturesGet_Call(struct PCtrl *p, int handle, int *pVersion, int *pData, void *pHfpResult)
    __asm__("FUN_0814910c");

extern const char msg_rfcData[] __asm__("s_083418b8");
extern const char msg_rfcVersion[] __asm__("s_083418fc");
extern const char msg_rfcResult[] __asm__("s_08341940");
extern const char str_rfcName[] __asm__("s_08341988");
extern const char msg_rfcInitFailed[] __asm__("s_083419a4");
extern const char msg_rfcTimeout[] __asm__("s_08341a04");
extern const char msg_rfcSendFailed[] __asm__("s_08341a50");

int PCtrl_BssHfpRemoteFeaturesGet_Call(struct PCtrl *p, int handle, int *pVersion, int *pData, void *pHfpResult)
{
    struct HfpRemoteFeaturesGet_resp resp;
    struct SysCallResp sc;
    struct HfpRemoteFeaturesGet_req req;
    void *result;
    int ret;

    result = pHfpResult;
    ret = 1;
    memset(&sc, 0, sizeof(sc));
    if (p != 0) {
        if (pData == 0)
            CDispatcher_SendError2Router(p->owner, msg_rfcData);
        else if (pVersion == 0)
            CDispatcher_SendError2Router(p->owner, msg_rfcVersion);
        else if (result == 0)
            CDispatcher_SendError2Router(p->owner, msg_rfcResult);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            __asm__ ("" : "+m" (result));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.handle = handle;
            req.owner = p->owner;
            resp.owner = p->owner;
            resp.pVersion = pVersion;
            resp.pData = pData;
            resp.pHfpResult = result;
            if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, str_rfcName, &req,
                                               sPCtrl_BssHfpRemoteFeaturesGet_callDataComposeFunc, &resp,
                                               sPCtrl_BssHfpRemoteFeaturesGet_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_rfcInitFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 60)) {
                case 0: {
                    register int z __asm__("r1") = 0;
                    __asm__ ("" : "+r" (z));
                    ret = z;
                }
                    break;
                case 4:
                    CDispatcher_SendError2Router(p->owner, msg_rfcTimeout);
                    break;
                default:
                    CDispatcher_SendError2Router(p->owner, msg_rfcSendFailed);
                }
            }
        }
    }
    return ret;
}
