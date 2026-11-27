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

struct DmlMgrDeRegisterDmlService_req {
    void *pBTAddress;
    void *pService;
    int pad8;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int PCtrl_ResultToValue(const char *name, int *out) __asm__("FUN_08149764");
int sPCtrl_DmlMgrDeRegisterDmlService_callDataComposeFunc(void *gcf, struct DmlMgrDeRegisterDmlService_req *arg)
    __asm__("FUN_081471a0");
int sPCtrl_DmlMgrDeRegisterDmlService_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_081471fc");
int PCtrl_DmlMgrDeRegisterDmlService_Call(struct PCtrl *m, char *pBTAddress, char *pService) __asm__("FUN_081470ac");

extern const char msg_badAddress[] __asm__("s_0833ea44");
extern const char msg_badService[] __asm__("s_0833ea90");
extern const char str_deRegister[] __asm__("s_0833ead8");
extern const char msg_initFailed[] __asm__("s_0833eaf4");
extern const char msg_callFailed[] __asm__("s_0833eb54");
extern const char msg_timeout[] __asm__("s_0833ebb0");
extern const char msg_sendFailed[] __asm__("s_0833ec0c");
extern const char id_address[] __asm__("s_0833aed8");
extern const char id_service[] __asm__("s_0833e3a0");
extern const char id_result[] __asm__("s_0833b794");

int PCtrl_DmlMgrDeRegisterDmlService_Call(struct PCtrl *m, char *pBTAddress, char *pService)
{
    int ret = 1;
    struct DmlMgrDeRegisterDmlService_req req;
    struct SysCallResp sc;
    int resp;

    memset(&sc, 0, sizeof(sc));
    if (m != 0) {
        if (pBTAddress == 0)
            CDispatcher_SendError2Router(m->owner, msg_badAddress);
        else if (pService == 0)
            CDispatcher_SendError2Router(m->owner, msg_badService);
        else {
            req.pBTAddress = pBTAddress;
            req.pService = pService;
            resp = ret;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_deRegister, &req,
                                               sPCtrl_DmlMgrDeRegisterDmlService_callDataComposeFunc, &resp,
                                               sPCtrl_DmlMgrDeRegisterDmlService_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
                case 0:
                    if (resp != 0)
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
    }
    return ret;
}

int sPCtrl_DmlMgrDeRegisterDmlService_callDataComposeFunc(void *gcf, struct DmlMgrDeRegisterDmlService_req *arg)
{
    register struct DmlMgrDeRegisterDmlService_req *req asm("r11") = arg;
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_address, arg->pBTAddress) != 0
             || GCFStruct_AppendStringFV(gcf, id_service, req->pService) != 0)
        ret = 1;
    return ret;
}

int sPCtrl_DmlMgrDeRegisterDmlService_respDataDecompFunc(void *gcf, int *resp)
{
    int ret = 0;
    const char *result = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_result, &result) != 0
             || PCtrl_ResultToValue(result, resp) != 0)
        ret = 1;
    return ret;
}
