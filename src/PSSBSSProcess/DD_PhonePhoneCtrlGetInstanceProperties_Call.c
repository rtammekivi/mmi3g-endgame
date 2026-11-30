/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[1];
};

struct DD_instPropsReq {
    struct DD *m;
    void *instance;
};

struct DD_instPropsResp {
    struct DD *m;
    char *address;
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
int sDD_PhoneCtrlGetInstanceProperties_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08088b38");
int sDD_PhoneCtrlGetInstanceProperties_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_08088ba0");

extern const char str_sysCall[] __asm__("s_08296f14");
extern const char msg_initFailed[] __asm__("s_08296f34");
extern const char msg_timeout[] __asm__("s_08296f9c");
extern const char msg_sendFailed[] __asm__("s_08296fe0");

int DD_PhonePhoneCtrlGetInstanceProperties_Call(struct DD *m, void *instance, char *address) __asm__("FUN_08088a48");

int DD_PhonePhoneCtrlGetInstanceProperties_Call(struct DD *m, void *instance, char *address)
{
    struct DD_instPropsResp resp;
    struct SysCallResp sc = {0};
    struct DD_instPropsReq req;
    int ret;

    if (m == 0)
        ret = 2;
    else {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        req.m = m;
        req.instance = instance;
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        resp.result = 2;
        resp.m = m;
        resp.address = address;
        ret = SysCallMgr_InitSysCallRespData(&sc, m->router, str_sysCall, &req,
                                             sDD_PhoneCtrlGetInstanceProperties_callDataComposeFunc, &resp,
                                             sDD_PhoneCtrlGetInstanceProperties_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(m->sysCallMgr, &sc, 10);
            switch (ret) {
            case 0:
                if (resp.result != 1)
                    ret = 1;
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
