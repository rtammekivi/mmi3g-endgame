/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdev_cfg {
    void *f0;
    void *router;
};

struct TTYdev {
    void *owner;
    struct TTYdev_cfg *cfg;
    char pad08[0xa8 - 0x08];
    void *sysCallMgr;
};

struct TTYdev_ConnectServiceReq {
    const char *instance;
    const char *service;
};

struct SysCallResp {
    char data[0x18];
};

int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sTTYdev_ConnectService_callDataComposeFunc(void *gcf, struct TTYdev_ConnectServiceReq *req) __asm__("FUN_0815f57c");
int sTTYdev_ConnectService_respDataDecompFunc(void *gcf, int *result) __asm__("FUN_0815f5c4");
int TTYdev_ConnectService(struct TTYdev *t, const char *instance, const char *service) __asm__("FUN_0815f604");

extern const char str_connectService[] __asm__("s_083514cc");

int TTYdev_ConnectService(struct TTYdev *t, const char *instance, const char *service)
{
    struct SysCallResp sc;
    struct TTYdev_ConnectServiceReq req;
    int result;

    req.instance = instance;
    req.service = service;
    if (SysCallMgr_InitSysCallRespData(&sc, t->cfg->router, str_connectService, &req,
                                       sTTYdev_ConnectService_callDataComposeFunc, &result,
                                       sTTYdev_ConnectService_respDataDecompFunc) != 0)
        return 0;
    if (SysCallMgr_Send(t->sysCallMgr, &sc, 30) != 0)
        return 0;
    return result == 1;
}
