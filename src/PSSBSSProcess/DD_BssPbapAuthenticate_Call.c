/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[1];
};

struct PbapAuth_req {
    void *owner;
    int handle;
    const char *user;
    const char *password;
};

struct PbapAuth_resp {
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
int sDD_BssPbapAuthenticate_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08089584");
int sDD_BssPbapAuthenticate_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_08089620");
int DD_BssPbapAuthenticate_Call(struct DD *p, int handle, const char *user, const char *password) __asm__("FUN_08089498");

extern const char str_auth[] __asm__("s_08297aa0");
extern const char msg_initFailed[] __asm__("s_08297ab8");
extern const char msg_callFailed[] __asm__("s_08297b10");
extern const char msg_timeout[] __asm__("s_08297b5c");
extern const char msg_sendFailed[] __asm__("s_08297ba8");

int DD_BssPbapAuthenticate_Call(struct DD *p, int handle, const char *user, const char *password)
{
    struct PbapAuth_req req;
    struct SysCallResp sc = {0};
    struct PbapAuth_resp resp;
    int ret = 1;

    if (p != 0) {
        req.handle = handle;
        req.user = user;
        req.password = password;
        req.owner = p->owner;
        resp.result = 15;
        resp.owner = p->owner;
        if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_auth, &req, sDD_BssPbapAuthenticate_callDataComposeFunc,
                                           &resp, sDD_BssPbapAuthenticate_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(p->owner, msg_initFailed);
        else {
            switch (SysCallMgr_Send(p->sysCallMgr, &sc, 60)) {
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
