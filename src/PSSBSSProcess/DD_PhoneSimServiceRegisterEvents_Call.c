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
int sDD_SimServiceRegisterEvents_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08088890");
int sDD_SimServiceRegisterEvents_respDataDecompFunc(void *gcf, struct DDResp *resp) __asm__("FUN_080889b4");

extern const char str_sysCall[] __asm__("s_08296a60");
extern const char msg_initFailed[] __asm__("s_08296a7c");
extern const char msg_timeout[] __asm__("s_08296adc");
extern const char msg_sendFailed[] __asm__("s_08296b1c");

int DD_PhoneSimServiceRegisterEvents_Call(struct DD *m, void *events) __asm__("FUN_080887a4");

int DD_PhoneSimServiceRegisterEvents_Call(struct DD *m, void *events)
{
    struct SysCallResp sc = {0};
    struct DDReq req;
    struct DDResp resp;
    int ret = 1;

    if (m == 0)
        ret = 2;
    else {
        StarRec_PAL_memset(&req, 0, sizeof(req));
        req.m = m;
        req.events = events;
        StarRec_PAL_memset(&resp, 0, sizeof(resp));
        resp.result = ret;
        resp.m = m;
        ret = SysCallMgr_InitSysCallRespData(&sc, m->router, str_sysCall, &req,
                                             sDD_SimServiceRegisterEvents_callDataComposeFunc, &resp,
                                             sDD_SimServiceRegisterEvents_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(m->sysCallMgr, &sc, 10);
            switch (ret) {
            case 0:
                if (resp.result != 0)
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
