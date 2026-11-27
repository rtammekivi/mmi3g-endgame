/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_svc {
    int f0;
    void *router;
};

struct PCtrl {
    void *owner;
    struct PCtrl_svc *svc;
    char pad8[0x1c - 8];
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
int PCtrlBssGapError_toStr(int v, const char **out) __asm__("FUN_081496bc");
int PCtrlBssGapError_fromStr(const char *s, int *out) __asm__("FUN_081496a0");
int PCtrlBssGapReason_toStr(int v, const char **out) __asm__("FUN_08149748");
int sPCtrl_BSSServiceDisconnected_callDataComposeFunc(void *gcf, void *arg) __asm__("FUN_08145344");
int sPCtrl_BSSServiceDisconnected_respDataDecompFunc(void *gcf, int *error) __asm__("FUN_081453e0");
int PCtrl_BSSServiceDisconnected_Call(struct PCtrl *m, int handle, int reason, int connected) __asm__("FUN_0814525c");

extern const char str_serviceDisconnected[] __asm__("s_0833c33c");
extern const char msg_initFailed[] __asm__("s_0833c358");
extern const char msg_callFailed[] __asm__("s_0833c3b4");
extern const char msg_timeout[] __asm__("s_0833c40c");
extern const char msg_sendFailed[] __asm__("s_0833c464");
extern const char id_error[] __asm__("s_0833a9b4");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char id_reason[] __asm__("s_0833c4b4");

int PCtrl_BSSServiceDisconnected_Call(struct PCtrl *m, int handle, int reason, int connected)
{
    int ret = 1;
    struct ServiceDisconnected_req req;
    struct SysCallResp sc = {0};
    int error;
    int r;

    if (m != 0) {
        req.reason = reason;
        req.handle = handle;
        req.error = connected == 1 ? 0 : 5;
        error = 1;
        if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_serviceDisconnected, &req,
                                           sPCtrl_BSSServiceDisconnected_callDataComposeFunc, &error,
                                           sPCtrl_BSSServiceDisconnected_respDataDecompFunc) != 0)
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

int sPCtrl_BSSServiceDisconnected_callDataComposeFunc(void *gcf, void *arg)
{
    struct ServiceDisconnected_req *req = arg;
    int ret = 0;
    const char *error = 0;
    const char *reason = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (PCtrlBssGapError_toStr(req->error, &error) != 0)
        ret = 1;
    else if (PCtrlBssGapReason_toStr(req->reason, &reason) != 0)
        ret = 1;
    else if (GCFStruct_AppendIdentFV(gcf, id_error, error) != 0)
        ret = 1;
    else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0)
        ret = 1;
    else if (GCFStruct_AppendIdentFV(gcf, id_reason, reason) != 0)
        ret = 1;
    return ret;
}

int sPCtrl_BSSServiceDisconnected_respDataDecompFunc(void *gcf, int *error)
{
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (error == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0
             || PCtrlBssGapError_fromStr(ident, error) != 0)
        ret = 1;
    return ret;
}
