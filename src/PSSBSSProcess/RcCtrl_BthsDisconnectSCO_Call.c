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
int sRcCtrl_BthsDisconnectSCO_callDataComposeFunc(void *gcf, int *req) __asm__("FUN_0811fbf8");
int sRcCtrl_BthsDisconnectSCO_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_0811fc34");
int RcCtrl_BthsDisconnectSCO_Call(struct RcCtrl *rc, struct RcCtrl_inst *pRcData,
                               const char **ppResultOfReceiver) __asm__("FUN_0811fad8");

extern const char *const RcCtrl_ResultNames[] __asm__("d_083a0907+0x10335");
extern const char msg_badResult[] __asm__("s_0830cc84");
extern const char msg_badData[] __asm__("s_0830ce50");
extern const char str_sysCall[] __asm__("s_0830ce90");
extern const char msg_initFailed[] __asm__("s_0830cea8");
extern const char msg_callFailed[] __asm__("s_0830cf00");
extern const char msg_timeout[] __asm__("s_0830cf4c");
extern const char msg_sendFailed[] __asm__("s_0830cf9c");

int RcCtrl_BthsDisconnectSCO_Call(struct RcCtrl *rc, struct RcCtrl_inst *pRcData, const char **ppResultOfReceiver)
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
                                           sRcCtrl_BthsDisconnectSCO_callDataComposeFunc, &resp,
                                           sRcCtrl_BthsDisconnectSCO_respDataDecompFunc) != 0) {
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
