/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[1];
};

struct DmlProps_req {
    const char *address;
    const char *service;
};

struct DmlProps_resp {
    void *modelData;
    int f04;
    int f08;
    int count;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDD_DmlMgrGetDeviceProperties_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08085bf8");
int sDD_DmlMgrGetDeviceProperties_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_08085c54");

extern const char msg_badAddress[] __asm__("s_082931e4");
extern const char msg_badService[] __asm__("s_0829322c");
extern const char msg_badModelData[] __asm__("s_08293270");
extern const char str_sysCall[] __asm__("s_082932bc");
extern const char msg_initFailed[] __asm__("s_082932d8");
extern const char msg_timeout[] __asm__("s_08293334");
extern const char msg_sendFailed[] __asm__("s_0829338c");

int DD_DmlMgrGetDeviceProperties_Call(struct DD *p, const char *address, const char *service, void *modelData) __asm__("FUN_08085afc");

int DD_DmlMgrGetDeviceProperties_Call(struct DD *p, const char *address, const char *service, void *modelData)
{
    struct DmlProps_resp resp;
    struct SysCallResp sc = {0};
    struct DmlProps_req req;
    int ret = 1;

    if (p != 0) {
        if (address == 0)
            CDispatcher_SendError2Router(p->owner, msg_badAddress);
        else if (service == 0)
            CDispatcher_SendError2Router(p->owner, msg_badService);
        else if (modelData == 0)
            CDispatcher_SendError2Router(p->owner, msg_badModelData);
        else {
            resp.count = 0;
            req.address = address;
            req.service = service;
            resp.modelData = modelData;
            if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_sysCall, &req,
                                               sDD_DmlMgrGetDeviceProperties_callDataComposeFunc, &resp,
                                               sDD_DmlMgrGetDeviceProperties_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
                case 0:
                    ret = 0;
                    break;
                case 4:
                    CDispatcher_SendError2Router(p->owner, msg_timeout);
                    break;
                default:
                    CDispatcher_SendError2Router(p->owner, msg_sendFailed);
                }
            }
        }
    }
    return ret;
}
