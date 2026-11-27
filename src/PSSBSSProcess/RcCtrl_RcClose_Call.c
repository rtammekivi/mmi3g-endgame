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
    char pad0[0xac];
    char *closeCallName;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int RemoteCtrlResult_FromString(const char *s, int *value) __asm__("FUN_08102b24");
int RcCtrl_RcClose_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811d42c");
int sRcCtrl_RcClose_respDataDecompFunc(void *gcf, int *result) __asm__("FUN_0811d4fc");

extern const char msg_badRcData[] __asm__("s_0830aa1c");
extern const char msg_initFailed[] __asm__("s_0830aa50");
extern const char msg_callFailed[] __asm__("s_0830aaa0");
extern const char msg_timeout[] __asm__("s_0830aae0");
extern const char msg_sendFailed[] __asm__("s_0830ab20");
extern const char id_result[] __asm__("s_0830a6d4");

int RcCtrl_RcClose_Call(struct RcCtrl *rc, struct RcData *pRcData)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    int result;
    int r;

    if (rc != 0) {
        if (pRcData == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badRcData);
        else {
            result = 0;
            if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, pRcData->closeCallName, 0, 0, &result,
                                               sRcCtrl_RcClose_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(rc->owner, msg_initFailed);
            else {
                r = SysCallMgr_Send(rc->sysCallMgr, &sc, 10);
                switch (r) {
                case 0:
                    if (result != 1)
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
    asm volatile ("" : : "r" (pRcData));
    return ret;
}

int sRcCtrl_RcClose_respDataDecompFunc(void *gcf, int *result)
{
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (result == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0
             || RemoteCtrlResult_FromString(ident, result) != 0)
        ret = 1;
    return ret;
}
