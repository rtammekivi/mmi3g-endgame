/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DmlMgr_cfg {
    int f00;
    const char *router;
};

struct DmlMgr {
    void *owner;
    struct DmlMgr_cfg *cfg;
    char pad08[0x10 - 0x08];
    void *sysCallMgr;
};

struct DmlMgr_identifyResp {
    int result;
    void *deviceData;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDmlMgr_IdentifyModel_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_0804b898");

extern const char msg_badDeviceData[] __asm__("s_0824076c");
extern const char msg_initFailed[] __asm__("s_082407ac");
extern const char msg_callFailed[] __asm__("s_08240800");
extern const char msg_timeout[] __asm__("s_08240834");
extern const char msg_sendFailed[] __asm__("s_08240868");

int DmlMgr_IdentifyModel_Call(struct DmlMgr *m, const char *name, void *deviceData) __asm__("FUN_0804b7c0");

int DmlMgr_IdentifyModel_Call(struct DmlMgr *m, const char *name, void *deviceData)
{
    struct SysCallResp sc = {0};
    struct DmlMgr_identifyResp resp;
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (deviceData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badDeviceData);
    } else {
        resp.result = 1;
        resp.deviceData = deviceData;
        if (SysCallMgr_InitSysCallRespData(&sc, m->cfg->router, name, 0, 0, &resp,
                                           sDmlMgr_IdentifyModel_respDataDecompFunc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        } else {
            switch (SysCallMgr_Send(m->sysCallMgr, &sc, 60)) {
            case 0:
                if (resp.result != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_callFailed);
                }
                break;
            case 4:
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_timeout);
                break;
            default:
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
