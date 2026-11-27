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

struct RcData {
    char pad0[0xa4];
    int handle;
    char pada8[0xb4 - 0xa8];
    char address[0x20];
};

struct HspDisconnect_req {
    char *address;
    int handle;
};

struct GCFStruct {
    int type;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int HspGwResult_FromString(const char *s, int *value) __asm__("FUN_08102b40");
int RcCtrl_BSSHSPDisconnect_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811dbe4");
int sRcCtrl_BSSHSPDisconnect_callDataComposeFunc(void *gcf, struct HspDisconnect_req *req) __asm__("FUN_0811dccc");
int sRcCtrl_BSSHSPDisconnect_respDataDecompFunc(struct GCFStruct *gcf, int *result) __asm__("FUN_0811dd08");

extern const char msg_badRcData[] __asm__("s_0830b08c");
extern const char str_hspDisconnect[] __asm__("s_0830b0cc");
extern const char msg_initFailed[] __asm__("s_0830b0e4");
extern const char msg_callFailed[] __asm__("s_0830b13c");
extern const char msg_timeout[] __asm__("s_0830b188");
extern const char msg_sendFailed[] __asm__("s_0830b1d4");
extern const char id_handle[] __asm__("s_0830a9f4");
extern const char id_result[] __asm__("s_0830a6d4");

int RcCtrl_BSSHSPDisconnect_Call(struct RcCtrl *rc, struct RcData *pRcData)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    struct HspDisconnect_req req;
    int result;
    int r;

    if (rc != 0) {
        if (pRcData == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badRcData);
        else {
            req.handle = pRcData->handle;
            req.address = pRcData->address;
            result = 3;
            if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, str_hspDisconnect, &req,
                                               sRcCtrl_BSSHSPDisconnect_callDataComposeFunc, &result,
                                               sRcCtrl_BSSHSPDisconnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(rc->owner, msg_initFailed);
            else {
                r = SysCallMgr_Send(rc->sysCallMgr, &sc, 60);
                switch (r) {
                case 0:
                    if (result != 0)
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
    }
    return ret;
}

int sRcCtrl_BSSHSPDisconnect_callDataComposeFunc(void *gcf, struct HspDisconnect_req *req)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0)
        ret = 1;
    return ret;
}

int sRcCtrl_BSSHSPDisconnect_respDataDecompFunc(struct GCFStruct *gcf, int *result)
{
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (result == 0)
        ret = 2;
    else if (gcf->type != 2
             || GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0
             || HspGwResult_FromString(ident, result) != 0)
        ret = 1;
    return ret;
}
