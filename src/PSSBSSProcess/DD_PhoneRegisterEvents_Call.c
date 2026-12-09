/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[1];
};

struct DDReq {
    struct DD *m;
    void *events;
};

struct DDResp {
    struct DD *m;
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
int sDD_PhoneRegisterEvents_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08087d18");
int sDD_PhoneRegisterEvents_respDataDecompFunc(void *gcf, struct DDResp *resp) __asm__("FUN_08087e3c");

extern const char d_08290d14[] __asm__("d_08290d14");
extern const char msg_initFailed[] __asm__("s_082959e4");
extern const char str_sysCall[] __asm__("s_08295a3c");
extern const char msg_timeout[] __asm__("s_08295a4c");
extern const char msg_sendFailed[] __asm__("s_08295a80");

int DD_PhoneRegisterEvents_Call(struct DD *m, const char *prefix, void *events) __asm__("FUN_08087bf8");

int DD_PhoneRegisterEvents_Call(struct DD *m, const char *prefix, void *events)
{
    struct SysCallResp sc = {0};
    char name[64];
    struct DDReq req;
    struct DDResp resp;
    int ret;

    name[0] = d_08290d14[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m == 0)
        ret = 2;
    else if (prefix == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_initFailed);
    } else if (events == 0) {
        ret = 2;
        CDispatcher_SendError2Router(m->owner, msg_initFailed);
    } else {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        req.events = events;
        req.m = m;
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        resp.m = m;
        resp.result = 0;
        ret = sDeviceData_CreateSysCallName(m, prefix, str_sysCall, name);
        if (ret == 0) {
            ret = SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req,
                                                 sDD_PhoneRegisterEvents_callDataComposeFunc, &resp,
                                                 sDD_PhoneRegisterEvents_respDataDecompFunc);
            if (ret != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 10);
                switch (ret) {
                case 0:
                    if (resp.result != 0)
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
