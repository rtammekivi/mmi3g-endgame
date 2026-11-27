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
struct BssGapServiceConnected_req {
    int handle;
    int error;
};

int sDCtrl_BssGapServiceConnected_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_080b67b8");
int sDCtrl_BssGapServiceConnected_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080b682c");
int DCtrl_BssGapServiceConnected_Call(struct DCtrl *d, int handle, int status) __asm__("FUN_080b66d8");

extern const char str_name[] __asm__("s_082d573c");
extern const char msg_initFailed[] __asm__("s_082d5758");
extern const char msg_callFailed[] __asm__("s_082d57b4");
extern const char msg_timeout[] __asm__("s_082d5808");
extern const char msg_sendFailed[] __asm__("s_082d585c");

int DCtrl_BssGapServiceConnected_Call(struct DCtrl *d, int handle, int status)
{
    int ret = 0;
    struct SysCallResp sc;
    struct BssGapServiceConnected_req req;
    int resp;

    memset(&sc, 0, sizeof(sc));
    if (d != 0) {
        req.handle = handle;
        req.error = (status != 1) * 2;
        resp = 1;
        ret = SysCallMgr_InitSysCallRespData(&sc, d->svc->router, str_name, &req,
                                             sDCtrl_BssGapServiceConnected_callDataComposeFunc, &resp,
                                             sDCtrl_BssGapServiceConnected_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(d->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(d->sysCallMgr, &sc, 10);
            switch (ret) {
            case 0:
                if (resp != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(d->owner, msg_callFailed);
                }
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
