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

struct ServiceConnected_req {
    int handle;
    int error;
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
int sRcCtrl_BSSServiceConnected_callDataComposeFunc(void *gcf, void *arg) __asm__("FUN_0811d62c");
int sRcCtrl_BSSServiceConnected_respDataDecompFunc(void *gcf, int *error) __asm__("FUN_0811d6a0");
int RcCtrl_BSSServiceConnected_Call(struct RcCtrl *rc, int handle, int connected) __asm__("FUN_0811d550");

extern const char str_serviceConnected[] __asm__("s_0830ab60");
extern const char msg_initFailed[] __asm__("s_0830ab7c");
extern const char msg_callFailed[] __asm__("s_0830abd8");
extern const char msg_timeout[] __asm__("s_0830ac28");
extern const char msg_sendFailed[] __asm__("s_0830ac7c");
extern const char id_error[] __asm__("s_0830a86c");
extern const char id_handle[] __asm__("s_0830a9f4");

int RcCtrl_BSSServiceConnected_Call(struct RcCtrl *rc, int handle, int connected)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    struct ServiceConnected_req req;
    int error;
    int r;

    if (rc != 0) {
        req.handle = handle;
        if (connected == 1)
            req.error = 0;
        else
            req.error = 3;
        error = 1;
        if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, str_serviceConnected, &req,
                                           sRcCtrl_BSSServiceConnected_callDataComposeFunc, &error,
                                           sRcCtrl_BSSServiceConnected_respDataDecompFunc) != 0)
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

int sRcCtrl_BSSServiceConnected_callDataComposeFunc(void *gcf, void *arg)
{
    struct ServiceConnected_req *req = arg;
    int ret = 0;
    const char *error = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GapError_ToString(req->error, &error) != 0
             || GCFStruct_AppendIdentFV(gcf, id_error, error) != 0
             || GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0)
        ret = 1;
    return ret;
}

int sRcCtrl_BSSServiceConnected_respDataDecompFunc(void *gcf, int *error)
{
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (error == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0
             || GapError_FromString(ident, error) != 0)
        ret = 1;
    return ret;
}
