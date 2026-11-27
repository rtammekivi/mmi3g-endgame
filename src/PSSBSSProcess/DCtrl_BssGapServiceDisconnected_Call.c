/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl_svc {
    int f0;
    const char *router;
};

struct DCtrl {
    void *owner;
    struct DCtrl_svc *svc;
    char pad8[0x48 - 8];
    void *sysCallMgr;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n);
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
struct BssGapServiceDisconnected_req {
    int error;
    int handle;
    int service;
};

int sDCtrl_BssGapServiceDisconnected_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_080b6970");
int sDCtrl_BssGapServiceDisconnected_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080b6a0c");
int DCtrl_BssGapServiceDisconnected_Call(struct DCtrl *d, int handle, int service, int status) __asm__("FUN_080b6880");

extern const char str_name[] __asm__("s_082d58b4");
extern const char msg_initFailed[] __asm__("s_082d58d0");
extern const char msg_callFailed[] __asm__("s_082d5930");
extern const char msg_timeout[] __asm__("s_082d5988");
extern const char msg_sendFailed[] __asm__("s_082d59e4");

int DCtrl_BssGapServiceDisconnected_Call(struct DCtrl *d, int handle, int service, int status)
{
    int ret = 0;
    struct BssGapServiceDisconnected_req req;
    struct SysCallResp sc;
    int resp;

    memset(&sc, 0, sizeof(sc));
    if (d != 0) {
        req.service = service;
        req.handle = handle;
        req.error = (status != 1) * 2;
        resp = 1;
        ret = SysCallMgr_InitSysCallRespData(&sc, d->svc->router, str_name, &req,
                                             sDCtrl_BssGapServiceDisconnected_callDataComposeFunc, &resp,
                                             sDCtrl_BssGapServiceDisconnected_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(d->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(d->sysCallMgr, &sc, 10);
            switch (ret) {
            case 0:
                if (resp != 0)
                    CDispatcher_SendError2Router(d->owner, msg_callFailed);
                break;
            case 4:
                CDispatcher_SendError2Router(d->owner, msg_timeout);
                break;
            default:
                CDispatcher_SendError2Router(d->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
