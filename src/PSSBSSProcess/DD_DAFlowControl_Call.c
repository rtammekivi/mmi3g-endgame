/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[0x5f0 - 0x5b0];
    char prefix[1];
};

struct DDReq {
    void *owner;
    int on;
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
int sDD_DAFlowControl_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08089388");
int sDD_DAFlowControl_respDataDecompFunc(void *gcf, struct DDResp *resp) __asm__("FUN_08089414");

extern const char d_08290d14[] __asm__("d_08290d14");
extern const char str_sysCall[] __asm__("s_08297778");
extern const char msg_nameFailed[] __asm__("s_08297788");
extern const char msg_initFailed[] __asm__("s_082977d8");
extern const char msg_timeout[] __asm__("s_08297828");
extern const char msg_sendFailed[] __asm__("s_08297858");

int DD_DAFlowControl_Call(struct DD *m, int on) __asm__("FUN_08089258");

int DD_DAFlowControl_Call(struct DD *m, int on)
{
    struct SysCallResp sc = {0};
    char name[64];
    struct DDReq req;
    struct DDResp resp;
    int ret = 1;

    name[0] = d_08290d14[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (m != 0) {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        req.owner = m->owner;
        req.on = on;
        resp.owner = m->owner;
        resp.result = 0;
        if (sDeviceData_CreateSysCallName(m, m->prefix, str_sysCall, name) != 0)
            CDispatcher_SendError2Router(m->owner, msg_nameFailed);
        else if (SysCallMgr_InitSysCallRespData(&sc, m->router, name, &req, sDD_DAFlowControl_callDataComposeFunc,
                                                &resp, sDD_DAFlowControl_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            switch (SysCallMgr_Send(m->sysCallMgr, &sc, 10)) {
            case 0:
                switch (resp.result) {
                case 1:
                case 3:
                    ret = 0;
                }
                break;
            case 4:
                CDispatcher_SendError2Router(m->owner, msg_timeout);
                break;
            default:
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
