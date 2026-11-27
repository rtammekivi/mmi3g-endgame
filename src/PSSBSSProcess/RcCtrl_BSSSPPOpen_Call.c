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

struct BSSSPPOpen_resp {
    int handle;
    int error;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sRcCtrl_BSSSPPOpen_respDataDecompFunc(void *gcf, void *arg) __asm__("FUN_0811eac8");
int RcCtrl_BSSSPPOpen_Call(struct RcCtrl *rc, int *pSvcHandle) __asm__("FUN_0811e9f0");

extern const char msg_badHandle[] __asm__("s_0830be58");
extern const char str_open[] __asm__("s_0830be94");
extern const char msg_initFailed[] __asm__("s_0830bea4");
extern const char msg_callFailed[] __asm__("s_0830bef8");
extern const char msg_timeout[] __asm__("s_0830bf38");
extern const char msg_sendFailed[] __asm__("s_0830bf78");

int RcCtrl_BSSSPPOpen_Call(struct RcCtrl *rc, int *pSvcHandle)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    struct BSSSPPOpen_resp resp;
    int r;

    if (rc != 0) {
        if (pSvcHandle == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badHandle);
        else {
            resp.handle = -1;
            resp.error = 3;
            if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, str_open, 0, 0, &resp,
                                               sRcCtrl_BSSSPPOpen_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(rc->owner, msg_initFailed);
            else {
                r = SysCallMgr_Send(rc->sysCallMgr, &sc, 10);
                switch (r) {
                case 0:
                    if (resp.error == 0) {
                        ret = 0;
                        *pSvcHandle = resp.handle;
                    } else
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
    }
    return ret;
}
