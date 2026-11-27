/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl_inst {
    char pad0[0xa4];
    int handle;
    char padA8[0xb4 - 0xa8];
    char address[0x20];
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

struct BSSHFPDisconnect_req {
    char *address;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sRcCtrl_BSSHFPDisconnect_callDataComposeFunc(void *gcf, struct BSSHFPDisconnect_req *req) __asm__("FUN_0811e5f0");
int sRcCtrl_BSSHFPDisconnect_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_0811e64c");
int RcCtrl_BSSHFPDisconnect_Call(struct RcCtrl *rc, struct RcCtrl_inst *pRcData) __asm__("FUN_0811e508");

extern const char msg_badData[] __asm__("s_0830b998");
extern const char str_sysCall[] __asm__("s_0830b9d8");
extern const char msg_initFailed[] __asm__("s_0830b9f0");
extern const char msg_callFailed[] __asm__("s_0830ba48");
extern const char msg_timeout[] __asm__("s_0830ba94");
extern const char msg_sendFailed[] __asm__("s_0830bae0");

int RcCtrl_BSSHFPDisconnect_Call(struct RcCtrl *rc, struct RcCtrl_inst *pRcData)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    struct BSSHFPDisconnect_req req;
    int resp;
    int r;

    if (rc != 0) {
        if (pRcData == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badData);
        else {
            req.handle = pRcData->handle;
            req.address = pRcData->address;
            resp = 3;
            if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, str_sysCall, &req,
                                               sRcCtrl_BSSHFPDisconnect_callDataComposeFunc, &resp,
                                               sRcCtrl_BSSHFPDisconnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(rc->owner, msg_initFailed);
            else {
                r = SysCallMgr_Send(rc->sysCallMgr, &sc, 10);
                switch (r) {
                case 0:
                    if (resp != 0)
                        CDispatcher_SendError2Router(rc->owner, msg_callFailed);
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
