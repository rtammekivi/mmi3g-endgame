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

struct BSSSPPConnect_req {
    char *address;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sRcCtrl_BSSSPPConnect_callDataComposeFunc(void *gcf, struct BSSSPPConnect_req *req) __asm__("FUN_0811eda0");
int sRcCtrl_BSSSPPConnect_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_0811edfc");
int RcCtrl_SwDlFsm(void *rc, void *slot, int cmd) __asm__("FUN_08104990");
int RcCtrl_BSSSPPConnect_Call(struct RcCtrl *rc, struct RcCtrl_inst *pRcData) __asm__("FUN_0811eca8");

extern const char msg_badData[] __asm__("s_0830c0ec");
extern const char str_sysCall[] __asm__("s_0830c128");
extern const char msg_initFailed[] __asm__("s_0830c13c");
extern const char msg_callFailed[] __asm__("s_0830c190");
extern const char msg_timeout[] __asm__("s_0830c1d4");
extern const char msg_sendFailed[] __asm__("s_0830c21c");

int RcCtrl_BSSSPPConnect_Call(struct RcCtrl *rc, struct RcCtrl_inst *pRcData)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    struct BSSSPPConnect_req req;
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
                                               sRcCtrl_BSSSPPConnect_callDataComposeFunc, &resp,
                                               sRcCtrl_BSSSPPConnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(rc->owner, msg_initFailed);
            else {
                r = SysCallMgr_Send(rc->sysCallMgr, &sc, 60);
                switch (r) {
                case 0:
                    if (resp != 0) {
                        CDispatcher_SendError2Router(rc->owner, msg_callFailed);
                        RcCtrl_SwDlFsm(rc, pRcData, 7);
                    } else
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
