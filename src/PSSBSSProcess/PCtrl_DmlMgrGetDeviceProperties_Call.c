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

struct PhoneModelData {
    char manufacturer[0x20];
    char model[0x20];
    char version[0x20];
};

struct DmlMgrGetDeviceProperties_req {
    char *pBTAddress;
    char *pService;
};

struct DmlMgrGetDeviceProperties_resp {
    struct PhoneModelData *pPhoneModelData;
    void *pppServiceList;
    void *pServiceCount;
    int result;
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
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int PCtrl_ResultToValue(const char *name, int *out) __asm__("FUN_08149764");
int sPCtrl_DmlMgrGetDeviceProperties_callDataComposeFunc(void *gcf, struct DmlMgrGetDeviceProperties_req *req)
    __asm__("FUN_08146f60");
int sPCtrl_DmlMgrGetDeviceProperties_respDataDecompFunc(void *gcf, struct DmlMgrGetDeviceProperties_resp *resp)
    __asm__("FUN_08146fbc");
int PCtrl_DmlMgrGetDeviceProperties_Call(struct PCtrl *m, char *pBTAddress, char *pService,
                                         struct PhoneModelData *pPhoneModelData, void *pppServiceList,
                                         void *pServiceCount) __asm__("FUN_08146e3c");

extern const char msg_badAddress[] __asm__("s_0833e784");
extern const char msg_badService[] __asm__("s_0833e7cc");
extern const char msg_badModelData[] __asm__("s_0833e814");
extern const char msg_badServiceList[] __asm__("s_0833e864");
extern const char str_getDeviceProperties[] __asm__("s_0833e8b0");
extern const char msg_initFailed[] __asm__("s_0833e8cc");
extern const char msg_callFailed[] __asm__("s_0833e92c");
extern const char msg_timeout[] __asm__("s_0833e988");
extern const char msg_sendFailed[] __asm__("s_0833e9e4");
extern const char id_address[] __asm__("s_0833aed8");
extern const char id_service[] __asm__("s_0833e3a0");
extern const char id_result[] __asm__("s_0833b794");
extern const char id_manufacturer[] __asm__("s_0833ea34");
extern const char id_model[] __asm__("s_0833bd9c");
extern const char id_version[] __asm__("s_0833be08");

int PCtrl_DmlMgrGetDeviceProperties_Call(struct PCtrl *m, char *pBTAddress, char *pService,
                                         struct PhoneModelData *pPhoneModelData, void *pppServiceList,
                                         void *pServiceCount)
{
    int ret = 1;
    struct DmlMgrGetDeviceProperties_resp resp;
    struct SysCallResp sc;
    struct DmlMgrGetDeviceProperties_req req;

    memset(&sc, 0, sizeof(sc));
    if (m != 0) {
        if (pBTAddress == 0)
            CDispatcher_SendError2Router(m->owner, msg_badAddress);
        else if (pService == 0)
            CDispatcher_SendError2Router(m->owner, msg_badService);
        else if (pPhoneModelData == 0)
            CDispatcher_SendError2Router(m->owner, msg_badModelData);
        else if (pppServiceList == 0)
            CDispatcher_SendError2Router(m->owner, msg_badServiceList);
        else {
            resp.result = 0;
            resp.pServiceCount = pServiceCount;
            req.pBTAddress = pBTAddress;
            req.pService = pService;
            resp.pppServiceList = pppServiceList;
            resp.pPhoneModelData = pPhoneModelData;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_getDeviceProperties, &req,
                                               sPCtrl_DmlMgrGetDeviceProperties_callDataComposeFunc, &resp,
                                               sPCtrl_DmlMgrGetDeviceProperties_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 60)) {
                case 0:
                    if (resp.result != 0)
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
