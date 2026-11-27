/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[1];
};

struct SysCallResp {
    char data[0x18];
};

struct PBReq {
    const char *address;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sPB_BssPbapDisconnect_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_0805c06c");
int sPB_BssPbapDisconnect_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_0805c0c8");
int PB_BssPbapDisconnect_Call(struct PB *p, int handle, const char *address) __asm__("FUN_0805bf8c");

extern const char msg_badAddress[] __asm__("s_08257170");
extern const char str_disconnect[] __asm__("s_08257294");
extern const char msg_initFailed[] __asm__("s_082572a8");
extern const char msg_callFailed[] __asm__("s_082572fc");
extern const char msg_timeout[] __asm__("s_08257344");
extern const char msg_sendFailed[] __asm__("s_0825738c");

int PB_BssPbapDisconnect_Call(struct PB *p, int handle, const char *address)
{
    int ret = 1;
    struct SysCallResp sc = {0};
    struct PBReq req;
    int resp;

    if (p != 0) {
        if (address == 0)
            CDispatcher_SendError2Router(p->owner, msg_badAddress);
        else {
            resp = 15;
            req.handle = handle;
            req.address = address;
            if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_disconnect, &req,
                                               sPB_BssPbapDisconnect_callDataComposeFunc, &resp,
                                               sPB_BssPbapDisconnect_respDataDecompFunc) != 0)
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
