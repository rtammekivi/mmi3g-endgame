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

struct BSSHFPOpen_resp {
    int handle;
    int error;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int HfpGwError_FromString(const char *s, int *value) __asm__("FUN_08102b5c");
int sRcCtrl_BSSHFPOpen_respDataDecompFunc(void *gcf, struct BSSHFPOpen_resp *resp) __asm__("FUN_0811e190");
int RcCtrl_BSSHFPOpen_Call(struct RcCtrl *rc, int *pSvcHandle) __asm__("FUN_0811e0b8");

extern const char msg_badHandle[] __asm__("s_0830b598");
extern const char str_open[] __asm__("s_0830b5d4");
extern const char msg_initFailed[] __asm__("s_0830b5e4");
extern const char msg_callFailed[] __asm__("s_0830b638");
extern const char msg_timeout[] __asm__("s_0830b678");
extern const char msg_sendFailed[] __asm__("s_0830b6b8");
extern const char id_error[] __asm__("s_0830a86c");
extern const char id_handle[] __asm__("s_0830a9f4");

int RcCtrl_BSSHFPOpen_Call(struct RcCtrl *rc, int *pSvcHandle)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    struct BSSHFPOpen_resp resp;
    int r;

    if (rc != 0) {
        if (pSvcHandle == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badHandle);
        else {
            resp.handle = -1;
            resp.error = 3;
            if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, str_open, 0, 0, &resp,
                                               sRcCtrl_BSSHFPOpen_respDataDecompFunc) != 0)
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

int sRcCtrl_BSSHFPOpen_respDataDecompFunc(void *gcf, struct BSSHFPOpen_resp *arg)
{
    register struct BSSHFPOpen_resp *resp asm ("r8") = arg;
    int *handle = 0;
    int ret = 0;
    const char *ident = 0;
    int busy;

    asm ("" : "=r" (busy));
    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0
             || HfpGwError_FromString(ident, &resp->error) != 0
             || ({ int r_ = GCFStruct_GetInteger(gcf, id_handle, &handle); asm volatile ("" : : "r" (busy)); r_; }) != 0)
        ret = 1;
    else
        resp->handle = *handle;
    return ret;
}
