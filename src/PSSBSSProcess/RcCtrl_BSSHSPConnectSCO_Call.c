/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl_inst {
    char pad0[0xa4];
    int handle;
};

struct RcCtrl_svc {
    int f0;
    void *router;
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

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int HspGwResult_FromString(const char *s, int *value) __asm__("FUN_08102b40");
int sRcCtrl_BSSHSPConnectSCO_callDataComposeFunc(void *gcf, int *req) __asm__("FUN_0811de84");
int sRcCtrl_BSSHSPConnectSCO_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_0811dec0");
int RcCtrl_BSSHSPConnectSCO_Call(struct RcCtrl *rc, struct RcCtrl_inst *pRcData, const char **ppResultOfReceiver) __asm__("FUN_0811dd64");

extern const char *const RcCtrl_ResultNames[] __asm__("d_083a0907+0x10335");
extern const char msg_badResult[] __asm__("s_0830b21c");
extern const char msg_badData[] __asm__("s_0830b268");
extern const char str_sysCall[] __asm__("s_0830b2a8");
extern const char msg_initFailed[] __asm__("s_0830b2c0");
extern const char msg_callFailed[] __asm__("s_0830b318");
extern const char msg_timeout[] __asm__("s_0830b364");
extern const char msg_sendFailed[] __asm__("s_0830b3b0");
extern const char id_handle[] __asm__("s_0830a9f4");
extern const char id_result[] __asm__("s_0830a6d4");

int RcCtrl_BSSHSPConnectSCO_Call(struct RcCtrl *rc, struct RcCtrl_inst *pRcData, const char **ppResultOfReceiver)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    int resp;
    int req;
    int r;

    if (ppResultOfReceiver == 0)
        CDispatcher_SendError2Router(rc->owner, msg_badResult);
    else if (rc == 0)
        *ppResultOfReceiver = RcCtrl_ResultNames[3];
    else if (pRcData == 0) {
        *ppResultOfReceiver = RcCtrl_ResultNames[3];
        CDispatcher_SendError2Router(rc->owner, msg_badData);
    } else {
        req = pRcData->handle;
        resp = 3;
        if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, str_sysCall, &req,
                                           sRcCtrl_BSSHSPConnectSCO_callDataComposeFunc, &resp,
                                           sRcCtrl_BSSHSPConnectSCO_respDataDecompFunc) != 0) {
            *ppResultOfReceiver = RcCtrl_ResultNames[2];
            CDispatcher_SendError2Router(rc->owner, msg_initFailed);
        } else {
            r = SysCallMgr_Send(rc->sysCallMgr, &sc, 10);
            switch (r) {
            case 0:
                if (resp != 0) {
                    *ppResultOfReceiver = RcCtrl_ResultNames[2];
                    CDispatcher_SendError2Router(rc->owner, msg_callFailed);
                } else {
                    *ppResultOfReceiver = RcCtrl_ResultNames[1];
                    ret = 0;
                }
                break;
            case 4:
                *ppResultOfReceiver = RcCtrl_ResultNames[0];
                CDispatcher_SendError2Router(rc->owner, msg_timeout);
                break;
            default:
                *ppResultOfReceiver = RcCtrl_ResultNames[2];
                CDispatcher_SendError2Router(rc->owner, msg_sendFailed);
            }
        }
    }
    asm volatile ("" : : "r" (pRcData));
    return ret;
}

int sRcCtrl_BSSHSPConnectSCO_callDataComposeFunc(void *gcf, int *req)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, id_handle, *req) != 0)
        ret = 1;
    return ret;
}

int sRcCtrl_BSSHSPConnectSCO_respDataDecompFunc(void *gcf, int *resp)
{
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0 || HspGwResult_FromString(ident, resp) != 0)
        ret = 1;
    return ret;
}
