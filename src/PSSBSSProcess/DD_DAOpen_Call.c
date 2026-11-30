/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[0x5f0 - 0x5b0];
    char prefix[1];
};

struct DAOpen_req {
    void *owner;
    const char *commInstName;
    int handle;
    const char *service;
    const char *format;
};

struct DDResp {
    void *owner;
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
int sDD_DAOpen_CallDataComposeFunc(void *gcf, void *req) __asm__("FUN_08085470");
int sDD_DAOpen_respDataDecompFunc(void *gcf, struct DDResp *resp) __asm__("FUN_0808553c");

extern const char d_08290d14[] __asm__("d_08290d14");
extern const char msg_badCommInstName[] __asm__("s_082926b8");
extern const char msg_badService[] __asm__("s_082926f0");
extern const char msg_badFormat[] __asm__("s_08292720");
extern const char str_open[] __asm__("s_08292754");
extern const char msg_nameFailed[] __asm__("s_0829275c");
extern const char msg_initFailed[] __asm__("s_082927a4");
extern const char msg_timeout[] __asm__("s_082927f0");
extern const char msg_sendFailed[] __asm__("s_08292818");

int DD_DAOpen_Call(struct DD *m, const char *pCommInstName, int handle, const char *pService, const char *pVcardFormat) __asm__("FUN_080852ec");

int DD_DAOpen_Call(struct DD *m, const char *pCommInstName, int handle, const char *pService, const char *const pVcardFormat)
{
    struct DAOpen_req req;
    struct SysCallResp sc;
    char name[64];
    struct DDResp resp;
    int ret = 1;

    memset(&sc, 0, sizeof(sc));
    name[0] = d_08290d14[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m != 0) {
        if (pCommInstName == 0)
            CDispatcher_SendError2Router(m->owner, msg_badCommInstName);
        else if (pService == 0)
            CDispatcher_SendError2Router(m->owner, msg_badService);
        else if (pVcardFormat == 0)
            CDispatcher_SendError2Router(m->owner, msg_badFormat);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = m->owner;
            req.commInstName = pCommInstName;
            req.service = pService;
            req.handle = handle;
            req.format = pVcardFormat;
            resp.owner = m->owner;
            resp.result = 0;
            if (sDeviceData_CreateSysCallName(m, m->prefix, str_open, name) != 0)
                CDispatcher_SendError2Router(m->owner, msg_nameFailed);
            else if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sDD_DAOpen_CallDataComposeFunc, &resp,
                                                    sDD_DAOpen_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 60)) {
                case 0:
                    if (resp.result == 1)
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
