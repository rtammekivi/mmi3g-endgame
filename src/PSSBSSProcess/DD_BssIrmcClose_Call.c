/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x5b0 - 0x0c];
    char router[1];
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDD_BssIrmcClose_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_08084f34");
int sDD_BssIrmcClose_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_08084f70");
int DD_BssIrmcClose_Call(struct DD *p, int handle) __asm__("FUN_08084e64");

extern const char str_irmcClose[] __asm__("s_08292334");
extern const char msg_initFailed[] __asm__("s_08292344");
extern const char msg_callFailed[] __asm__("s_08292394");
extern const char msg_timeout[] __asm__("s_082923d0");
extern const char msg_sendFailed[] __asm__("s_0829240c");

int DD_BssIrmcClose_Call(struct DD *p, int handle)
{
    struct SysCallResp sc = {0};
    int resp;
    int req;
    int ret = 1;

    if (p != 0) {
        resp = 15;
        req = handle;
        if (SysCallMgr_InitSysCallRespData(&sc, p->router, str_irmcClose, &req,
                                           sDD_BssIrmcClose_callDataComposeFunc, &resp,
                                           sDD_BssIrmcClose_respDataDecompFunc) != 0)
            CDispatcher_SendError2Router(p->owner, msg_initFailed);
        else {
            switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
            case 0:
                if (resp == 0)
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
