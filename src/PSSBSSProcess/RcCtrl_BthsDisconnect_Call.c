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

struct BthsDisconnect_req {
    char *address;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sRcCtrl_BthsDisconnect_callDataComposeFunc(void *gcf, struct BthsDisconnect_req *req) __asm__("FUN_0811f87c");
int sRcCtrl_BthsDisconnect_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_0811f8d8");
int RcCtrl_BthsDisconnect_Call(struct RcCtrl *rc, struct RcCtrl_inst *pRcData) __asm__("FUN_0811f794");

extern const char msg_badData[] __asm__("s_0830cb04");
extern const char str_sysCall[] __asm__("s_0830cb40");
extern const char msg_initFailed[] __asm__("s_0830cb54");
extern const char msg_callFailed[] __asm__("s_0830cbac");
extern const char msg_timeout[] __asm__("s_0830cbf4");
extern const char msg_sendFailed[] __asm__("s_0830cc3c");

int RcCtrl_BthsDisconnect_Call(struct RcCtrl *rc, struct RcCtrl_inst *pRcData)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    struct BthsDisconnect_req req;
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
                                               sRcCtrl_BthsDisconnect_callDataComposeFunc, &resp,
                                               sRcCtrl_BthsDisconnect_respDataDecompFunc) != 0)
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
