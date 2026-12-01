/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl_svc {
    int f0;
    const char *router;
};

struct DCtrl {
    void *owner;
    struct DCtrl_svc *svc;
    char destination[0x48 - 8];
    void *sysCallMgr;
};

struct SendData_req {
    int pad[2];
    void *featureValue;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n);
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GCFStruct_FreeFV(void *fv) __asm__("FUN_080484b4");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDCtrl_SendData_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_080b5d9c");
int sDCtrl_SendData_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080b5dd0");
int DCtrl_SendData_Call(struct DCtrl *d, void *pFeatureValue, char **pResult) __asm__("FUN_080b5c9c");

extern const char msg_badFeatureValue[] __asm__("s_082d4ee8");
extern const char msg_badResult[] __asm__("s_082d4f24");
extern const char msg_noDestination[] __asm__("s_082d4f64");
extern const char msg_initFailed[] __asm__("s_082d4fd0");

int DCtrl_SendData_Call(struct DCtrl *d, void *pFV, char **pResult)
{
    register void *pFeatureValue asm("r9") = pFV;
    int ret = 0;
    struct SendData_req req;
    struct SysCallResp sc;
    union { char *p; char c; } resp;

    memset(&sc, 0, sizeof(sc));
    if (d == 0)
        ret = 2;
    else if (pFeatureValue == 0) {
        ret = 2;
        CDispatcher_SendError2Router(d->owner, msg_badFeatureValue);
    } else if (pResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(d->owner, msg_badResult);
    } else if (StarRec_PAL_strlen(d->destination) == 0) {
        ret = 2;
        GCFStruct_FreeFV(pFeatureValue);
        CDispatcher_SendError2Router(d->owner, msg_noDestination);
    } else {
        resp.p = (char *)ret;
        req.featureValue = pFeatureValue;
        if (SysCallMgr_InitSysCallRespData(&sc, d->svc->router, d->destination, &req,
                                           sDCtrl_SendData_callDataComposeFunc, &resp,
                                           sDCtrl_SendData_respDataDecompFunc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(d->owner, msg_initFailed);
        } else {
            ret = SysCallMgr_Send(d->sysCallMgr, &sc, 20);
            if (ret == 0)
                *pResult = resp.p;
        }
    }
    asm ("" : "+r" (ret) : "r" (d));
    return ret;
}
