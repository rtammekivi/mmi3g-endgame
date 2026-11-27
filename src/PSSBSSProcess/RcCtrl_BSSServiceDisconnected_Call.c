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
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GapError_ToString(int value, const char **s) __asm__("FUN_08102c3c");
int GapError_FromString(const char *s, int *value) __asm__("FUN_08102c20");
int DisconnectReason_ToString(int value, const char **s) __asm__("FUN_08102c74");
int RcCtrl_BSSServiceDisconnected_Call(struct RcCtrl *rc, int handle, int reason, int connected) __asm__("FUN_0811d868");
int sRcCtrl_BSSServiceDisconnected_callDataComposeFunc(void *gcf, void *arg) __asm__("FUN_0811d950");
int sRcCtrl_BSSServiceDisconnected_respDataDecompFunc(void *gcf, int *error) __asm__("FUN_0811d9ec");

extern const char str_serviceDisconnected[] __asm__("s_0830ad94");
extern const char msg_initFailed[] __asm__("s_0830adb0");
extern const char msg_callFailed[] __asm__("s_0830ae10");
extern const char msg_timeout[] __asm__("s_0830ae68");
extern const char msg_sendFailed[] __asm__("s_0830aec0");
extern const char id_error[] __asm__("s_0830a86c");
extern const char id_handle[] __asm__("s_0830a9f4");
extern const char id_reason[] __asm__("s_0830af10");

int RcCtrl_BSSServiceDisconnected_Call(struct RcCtrl *rc, int handle, int reason, int connected)
{
    int ret = 1;
    struct ServiceDisconnected_req req;
    struct SysCallResp sc = {0};
    int error;
    int r;

    if (rc != 0) {
        req.reason = reason;
        req.handle = handle;
        if (connected == 1)
            req.error = 0;
        else
            req.error = 3;
        error = 1;
        if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, str_serviceDisconnected, &req,
                                           sRcCtrl_BSSServiceDisconnected_callDataComposeFunc, &error,
                                           sRcCtrl_BSSServiceDisconnected_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(rc->owner, msg_initFailed);
        else {
            r = SysCallMgr_Send(rc->sysCallMgr, &sc, 10);
            switch (r) {
            case 0:
                if (error != 0)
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
    return ret;
}
