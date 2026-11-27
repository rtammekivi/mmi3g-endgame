/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl_svc {
    int f0;
    const char *router;
};

struct RcCtrl {
    void *owner;
    struct RcCtrl_svc *svc;
    char pad8[0x18 - 8];
    void *sysCallMgr;
};

struct SysCallResp {
    char data[0x18];
};

struct DmlMgrGetDeviceProperties_req {
    char *pBTAddress;
    char *pService;
};

struct DmlMgrGetDeviceProperties_resp {
    void *pRcModelData;
    void *pppServiceList;
    void *pServiceCount;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sRcCtrl_DmlMgrGetDeviceProperties_callDataComposeFunc(void *gcf, void *arg) __asm__("FUN_0812008c");
int sRcCtrl_DmlMgrGetDeviceProperties_respDataDecompFunc(void *gcf, void *arg) __asm__("FUN_081200e8");
int RcCtrl_DmlMgrGetDeviceProperties_Call(struct RcCtrl *rc, char *pBTAddress, char *pService, void *pRcModelData,
                                          void *pppServiceList, void *pServiceCount) __asm__("FUN_0811ff70");

extern const char msg_badAddress[] __asm__("s_0830d3f8");
extern const char msg_badService[] __asm__("s_0830d444");
extern const char msg_badModel[] __asm__("s_0830d48c");
extern const char msg_badList[] __asm__("s_0830d4d8");
extern const char str_sysCall[] __asm__("s_0830d528");
extern const char msg_initFailed[] __asm__("s_0830d544");
extern const char msg_timeout[] __asm__("s_0830d5a4");
extern const char msg_sendFailed[] __asm__("s_0830d600");

int RcCtrl_DmlMgrGetDeviceProperties_Call(struct RcCtrl *rc, char *pBTAddress, char *pService, void *pRcModelData,
                                          void *pppServiceList, void *pServiceCount)
{
    int ret = 1;
    struct DmlMgrGetDeviceProperties_resp resp;
    struct SysCallResp sc = {0};
    struct DmlMgrGetDeviceProperties_req req;
    int r;

    if (rc != 0) {
        if (pBTAddress == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badAddress);
        else if (pService == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badService);
        else if (pRcModelData == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badModel);
        else if (pppServiceList == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badList);
        else {
            resp.result = 0;
            resp.pServiceCount = pServiceCount;
            req.pBTAddress = pBTAddress;
            req.pService = pService;
            resp.pppServiceList = pppServiceList;
            resp.pRcModelData = pRcModelData;
            if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, str_sysCall, &req,
                                               sRcCtrl_DmlMgrGetDeviceProperties_callDataComposeFunc, &resp,
                                               sRcCtrl_DmlMgrGetDeviceProperties_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(rc->owner, msg_initFailed);
            else {
                r = SysCallMgr_Send(rc->sysCallMgr, &sc, 10);
                switch (r) {
                case 0:
                    if (resp.result != 0)
                        CDispatcher_SendError2Router(rc->owner, msg_timeout);
                    else
                        ret = 0;
                    break;
                case 4:
                    CDispatcher_SendError2Router(rc->owner, msg_timeout);
                    break;
                default:
                    CDispatcher_SendError2Router(rc->owner, msg_sendFailed);
                }
            }
        }
    }
    return ret;
}
