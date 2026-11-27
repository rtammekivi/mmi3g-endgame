/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_svc {
    int f0;
    const char *router;
};

struct PCtrl {
    void *owner;
    struct PCtrl_svc *svc;
    char pad8[0x1c - 8];
    void *sysCallMgr;
};

struct DmlMgrRegisterDmlService_req {
    char *pBTAddress;
    char *pService;
    char *pSysCall;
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
int sPCtrl_DmlMgrRegisterDmlService_callDataComposeFunc(void *gcf, struct DmlMgrRegisterDmlService_req *req)
    __asm__("FUN_08146d7c");
int sPCtrl_DmlMgrRegisterDmlService_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_08146de8");
int PCtrl_DmlMgrRegisterDmlService_Call(struct PCtrl *m, char *pBTAddress, char *pService, char *pSysCall)
    __asm__("FUN_08146c74");

extern const char msg_badAddress[] __asm__("s_0833e528");
extern const char msg_badService[] __asm__("s_0833e570");
extern const char msg_badSysCall[] __asm__("s_0833e5b8");
extern const char str_register[] __asm__("s_0833e600");
extern const char msg_initFailed[] __asm__("s_0833e61c");
extern const char msg_callFailed[] __asm__("s_0833e67c");
extern const char msg_timeout[] __asm__("s_0833e6d4");
extern const char msg_sendFailed[] __asm__("s_0833e72c");
extern const char id_address[] __asm__("s_0833aed8");
extern const char id_service[] __asm__("s_0833e3a0");
extern const char id_syscall[] __asm__("s_0833e77c");
extern const char id_result[] __asm__("s_0833b794");

int PCtrl_DmlMgrRegisterDmlService_Call(struct PCtrl *m, char *pBTAddress, char *pService, char *pSysCall)
{
    int ret = 1;
    struct DmlMgrRegisterDmlService_req req;
    struct SysCallResp sc;
    int resp;

    memset(&sc, 0, sizeof(sc));
    if (m != 0) {
        if (pBTAddress == 0)
            CDispatcher_SendError2Router(m->owner, msg_badAddress);
        else if (pService == 0)
            CDispatcher_SendError2Router(m->owner, msg_badService);
        else if (pSysCall == 0)
            CDispatcher_SendError2Router(m->owner, msg_badSysCall);
        else {
            req.pBTAddress = pBTAddress;
            req.pService = pService;
            req.pSysCall = pSysCall;
            resp = ret;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_register, &req,
                                               sPCtrl_DmlMgrRegisterDmlService_callDataComposeFunc, &resp,
                                               sPCtrl_DmlMgrRegisterDmlService_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 60)) {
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
