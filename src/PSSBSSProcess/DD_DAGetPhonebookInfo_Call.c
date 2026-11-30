/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[0x5f0 - 0x5b0];
    char prefix[1];
};

struct DDPhonebookInfo;

struct DDReq {
    void *owner;
    struct DDPhonebookInfo *info;
    const char *service;
};

struct DDResp {
    void *owner;
    void *phonebooks;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDeviceData_CreateSysCallName(struct DD *m, const char *pPrefix, const char *pSysCall, char *completeSysCall) __asm__("FUN_08083cb0");
int sDD_DAGetPhonebookInfo_CallDataComposeFunc(void *gcf, void *req) __asm__("FUN_08086bbc");
int sDD_DAGetPhonebookInfo_respDataDecompFunc(void *gcf, struct DDResp *resp) __asm__("FUN_08086c8c");

extern const char d_08290d14[] __asm__("d_08290d14");
extern const char msg_badData[] __asm__("s_08294458");
extern const char msg_badService[] __asm__("s_0829449c");
extern const char msg_badPhonebooks[] __asm__("s_082944d8");
extern const char msg_badResult[] __asm__("s_08294518");
extern const char str_sysCall[] __asm__("s_08294560");
extern const char msg_initFailed[] __asm__("s_08294574");
extern const char msg_timeout[] __asm__("s_082945cc");
extern const char msg_sendFailed[] __asm__("s_08294600");

int DD_DAGetPhonebookInfo_Call(struct DD *m, struct DDPhonebookInfo *pPhoneModelData, const char *pService,
                               void *pPhonebooks, int *pDataAccessResult) __asm__("FUN_08086a30");

int DD_DAGetPhonebookInfo_Call(struct DD *m, struct DDPhonebookInfo *pPhoneModelData, const char *pService,
                               void *pPhonebooks, int *const pDataAccessResult)
{
    struct DDReq req;
    struct DDResp resp;
    struct SysCallResp sc;
    char name[64];
    int ret = 0;

    memset(&sc, 0, sizeof(sc));
    name[0] = d_08290d14[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (pPhoneModelData == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badData);
    } else if (pService == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badService);
    } else if (pPhonebooks == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badPhonebooks);
    } else if (pDataAccessResult == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_badResult);
    } else {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        req.owner = m->owner;
        req.info = pPhoneModelData;
        req.service = pService;
        resp.owner = m->owner;
        resp.phonebooks = pPhonebooks;
        resp.result = 0;
        ret = sDeviceData_CreateSysCallName(m, m->prefix, str_sysCall, name);
        if (ret == 0) {
            ret = SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sDD_DAGetPhonebookInfo_CallDataComposeFunc,
                                                 &resp, sDD_DAGetPhonebookInfo_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 10);
                switch (ret) {
                case 0:
                    *pDataAccessResult = resp.result;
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
