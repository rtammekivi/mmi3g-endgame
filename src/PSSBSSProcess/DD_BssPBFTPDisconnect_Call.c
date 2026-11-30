/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[1];
};

struct DDConnectReq {
    const char *address;
    int handle;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDD_BssPBFTPDisconnect_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_080891a0");
int sDD_BssPBFTPDisconnect_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080891fc");
int DD_BssPBFTPDisconnect_Call(struct DD *p, int handle, const char *address) __asm__("FUN_080890bc");

extern const char msg_badAddress[] __asm__("s_08297504");
extern const char str_disconnect[] __asm__("s_08297630");
extern const char msg_initFailed[] __asm__("s_08297648");
extern const char msg_callFailed[] __asm__("s_082976a0");
extern const char msg_timeout[] __asm__("s_082976e8");
extern const char msg_sendFailed[] __asm__("s_08297730");

int DD_BssPBFTPDisconnect_Call(struct DD *p, int handle, const char *address)
{
    struct SysCallResp sc = {0};
    struct DDConnectReq req;
    int resp;
    int ret = 1;

    if (p != 0) {
        if (address == 0)
            CDispatcher_SendError2Router(p->owner, msg_badAddress);
        else {
            resp = 15;
            req.handle = handle;
            req.address = address;
            if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_disconnect, &req,
                                               sDD_BssPBFTPDisconnect_callDataComposeFunc, &resp,
                                               sDD_BssPBFTPDisconnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 30)) {
                case 0:
                    if (resp != 0)
                        CDispatcher_SendError2Router(p->owner, msg_callFailed);
                    else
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
