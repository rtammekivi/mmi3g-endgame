/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[1];
};

struct DDReq {
    void *owner;
    int value;
};

struct DDResp {
    void *owner;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDD_BssFbusClose_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_080864b8");
int sDD_BssFbusClose_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_08086514");
int DD_BssFbusClose_Call(struct DD *p, int handle) __asm__("FUN_080863e4");

extern const char str_close[] __asm__("s_08293e1c");
extern const char msg_initFailed[] __asm__("s_08293e2c");
extern const char msg_callFailed[] __asm__("s_08293e7c");
extern const char msg_timeout[] __asm__("s_08293eb8");
extern const char msg_sendFailed[] __asm__("s_08293ef4");

int DD_BssFbusClose_Call(struct DD *p, int handle)
{
    struct SysCallResp sc = {0};
    struct DDReq req;
    struct DDResp resp;
    int ret = 1;

    if (p != 0) {
        req.owner = p->owner;
        req.value = handle;
        resp.owner = p->owner;
        resp.result = 2;
        if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_close, &req,
                                           sDD_BssFbusClose_callDataComposeFunc, &resp,
                                           sDD_BssFbusClose_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(p->owner, msg_initFailed);
        else {
            switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
            case 0:
                if (resp.result == 0)
                    ret = 0;
                else
                    CDispatcher_SendError2Router(p->owner, msg_callFailed);
                break;
            case 4:
                CDispatcher_SendError2Router(p->owner, msg_timeout);
                break;
            default:
                CDispatcher_SendError2Router(p->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
