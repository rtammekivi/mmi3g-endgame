/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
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
int sRcCtrl_BthsClose_callDataComposeFunc(void *gcf, int *req) __asm__("FUN_0811f56c");
int sRcCtrl_BthsClose_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_0811f5a8");
int RcCtrl_BthsClose_Call(struct RcCtrl *rc, int handle) __asm__("FUN_0811f4a0");

extern const char str_close[] __asm__("s_0830c87c");
extern const char msg_initFailed[] __asm__("s_0830c88c");
extern const char msg_callFailed[] __asm__("s_0830c8dc");
extern const char msg_timeout[] __asm__("s_0830c918");
extern const char msg_sendFailed[] __asm__("s_0830c958");

int RcCtrl_BthsClose_Call(struct RcCtrl *rc, int handle)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    int resp;
    int req;
    int r;

    if (rc != 0) {
        resp = 3;
        req = handle;
        if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, str_close, &req,
                                           sRcCtrl_BthsClose_callDataComposeFunc, &resp,
                                           sRcCtrl_BthsClose_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(rc->owner, msg_initFailed);
        else {
            r = SysCallMgr_Send(rc->sysCallMgr, &sc, 10);
            switch (r) {
            case 0:
                if (resp == 0)
                    ret = 0;
                else
                    CDispatcher_SendError2Router(rc->owner, msg_callFailed);
                break;
            case 4:
                CDispatcher_SendError2Router(rc->owner, msg_timeout);
                break;
            default:
                CDispatcher_SendError2Router(rc->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
