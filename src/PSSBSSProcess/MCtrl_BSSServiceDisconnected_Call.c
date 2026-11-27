/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_svc {
    int f0;
    void *router;
};

struct MCtrl {
    void *owner;
    struct MCtrl_svc *svc;
    char pad8[0x18 - 8];
    void *sysCallMgr;
};

struct ServiceDisconnected_req {
    int error;
    int handle;
    int reason;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sMCtrl_BSSServiceDisconnected_callDataComposeFunc(void *gcf, void *arg) __asm__("FUN_0822df7c");
int sMCtrl_BSSServiceDisconnected_respDataDecompFunc(void *gcf, int *error) __asm__("FUN_0822e018");
int MCtrl_BSSServiceDisconnected_Call(struct MCtrl *m, int handle, int reason, int connected) __asm__("FUN_0822de94");

extern const char str_serviceDisconnected[] __asm__("s_08397ac4");
extern const char msg_initFailed[] __asm__("s_08397ae0");
extern const char msg_callFailed[] __asm__("s_08397b3c");
extern const char msg_timeout[] __asm__("s_08397b94");
extern const char msg_sendFailed[] __asm__("s_08397bec");

int MCtrl_BSSServiceDisconnected_Call(struct MCtrl *m, int handle, int reason, int connected)
{
    int ret = 1;
    struct ServiceDisconnected_req req;
    struct SysCallResp sc = {0};
    int error;
    int r;

    if (m != 0) {
        req.reason = reason;
        req.handle = handle;
        req.error = connected != 1 ? 2 : 0;
        error = ret;
        if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_serviceDisconnected, &req,
                                           sMCtrl_BSSServiceDisconnected_callDataComposeFunc, &error,
                                           sMCtrl_BSSServiceDisconnected_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            r = SysCallMgr_Send(m->sysCallMgr, &sc, 10);
            switch (r) {
            case 0:
                if (error != 0)
                    CDispatcher_SendError2Router(m->owner, msg_callFailed);
                else
                    ret = 0;
                break;
            case 4:
                CDispatcher_SendError2Router(m->owner, msg_timeout);
                break;
            default:
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
