/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl_svc {
    int f0;
    const char *router;
};

struct RcCtrl {
    void *owner;
    struct RcCtrl_svc *svc;
    char pad8[0x18 - 8];
    void *sysCallMgr;
    char pad1c[0x2c - 0x1c];
    char *sendDataCallName;
};

struct SendData_req {
    int pad[2];
    void *featureValue;
};

struct SendData_resp {
    char *result;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int RcCtrl_SendData_Call(struct RcCtrl *rc, void *pFeatureValue, char **ppResultOfReceiver) __asm__("FUN_0811d6f4");
int sRcCtrl_SendData_callDataComposeFunc(void *gcf, struct SendData_req *req) __asm__("FUN_0811d7c4");
int sRcCtrl_SendData_respDataDecompFunc(void *gcf, char **result) __asm__("FUN_0811d7f8");

extern const char msg_badFeatureValue[] __asm__("s_0830acc8");
extern const char msg_badResult[] __asm__("s_0830ad04");
extern const char msg_initFailed[] __asm__("s_0830ad44");
extern const char id_error[] __asm__("s_0830a86c");

int RcCtrl_SendData_Call(struct RcCtrl *rc, void *pFeatureValue, char **ppResultOfReceiver)
{
    int ret = 0;
    struct SendData_req req;
    struct SysCallResp sc = {0};
    struct SendData_resp resp;

    if (rc == 0)
        ret = 2;
    else if (pFeatureValue == 0) {
        ret = 2;
        CDispatcher_SendError2Router(rc->owner, msg_badFeatureValue);
    } else if (ppResultOfReceiver == 0) {
        ret = 2;
        CDispatcher_SendError2Router(rc->owner, msg_badResult);
    } else {
        req.featureValue = pFeatureValue;
        resp.result = 0;
        if (SysCallMgr_InitSysCallRespData(&sc, rc->svc->router, rc->sendDataCallName, &req,
                                           sRcCtrl_SendData_callDataComposeFunc, &resp,
                                           sRcCtrl_SendData_respDataDecompFunc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(rc->owner, msg_initFailed);
        } else {
            ret = SysCallMgr_Send(rc->sysCallMgr, &sc, 20);
            if (ret == 0)
                *ppResultOfReceiver = resp.result;
        }
    }
    return ret;
}
