/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[0x60 - 0x20];
    char prefix[1];
};

struct PB_openReq {
    void *owner;
    const char *commInstName;
    long handle;
    const char *service;
};

struct PB_openResp {
    void *owner;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sPhonebook_CreateSysCallName(struct PB *m, const char *pPrefix, const char *pSysCall, char *completeSysCall) __asm__("FUN_080587c4");
int sPB_DAOpen_CallDataComposeFunc(void *gcf, void *data) __asm__("FUN_08059dc4");
int sPB_DAOpen_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_08059e70");

extern const char d_0825213b[] __asm__("d_0825213b");
extern const char msg_badCommInstName[] __asm__("s_082539bc");
extern const char msg_badService[] __asm__("s_082539f4");
extern const char str_sysCall[] __asm__("s_08253a24");
extern const char msg_initFailed[] __asm__("s_08253a2c");
extern const char msg_timeout[] __asm__("s_08253a78");
extern const char msg_sendFailed[] __asm__("s_08253aa0");

int PB_DAOpen_Call(struct PB *m, const char *pCommInstName, long handle, const char *pService) __asm__("FUN_08059c74");

int PB_DAOpen_Call(struct PB *m, const char *pCommInstName, long handle, const char *pService)
{
    int ret = 1;
    struct PB_openReq req;
    struct SysCallResp sc = {0};
    char name[64];
    struct PB_openResp resp;

    name[0] = d_0825213b[1];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m != 0) {
        if (pCommInstName == 0)
            CDispatcher_SendError2Router(m->owner, msg_badCommInstName);
        else if (pService == 0)
            CDispatcher_SendError2Router(m->owner, msg_badService);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = m->owner;
            req.handle = handle;
            resp.owner = m->owner;
            req.commInstName = pCommInstName;
            req.service = pService;
            resp.result = 0;
            if (sPhonebook_CreateSysCallName(m, m->prefix, str_sysCall, name) == 0) {
                if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sPB_DAOpen_CallDataComposeFunc,
                                                   &resp, sPB_DAOpen_respDataDecompFunc) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_initFailed);
                else {
                    switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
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
    }
    return ret;
}
