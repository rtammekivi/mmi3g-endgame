/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl_svc {
    int f0;
    const char *router;
};

struct DCtrl {
    void *owner;
    struct DCtrl_svc *svc;
    char pad8[0x48 - 8];
    void *sysCallMgr;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n);
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, const char *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sDCtrl_SetEventDestination_callDataComposeFunc(void *gcf, void *req) __asm__("FUN_080b6268");
int sDCtrl_SetEventDestination_respDataDecompFunc(void *gcf, void *resp) __asm__("FUN_080b62a4");
int DCtrl_SetEventDestination_Call(struct DCtrl *d) __asm__("FUN_080b61b0");

extern const char str_name[] __asm__("s_082d52d0");
extern const char msg_initFailed[] __asm__("s_082d52f0");
extern const char msg_timeout[] __asm__("s_082d534c");
extern const char msg_sendFailed[] __asm__("s_082d5384");

int DCtrl_SetEventDestination_Call(struct DCtrl *d)
{
    int ret = 0;
    struct SysCallResp sc;
    int resp;
    struct { const char *dest; } req;

    memset(&sc, 0, sizeof(sc));
    if (d == 0)
        ret = 2;
    else {
        resp = ret;
        req.dest = d->svc->router;
        if (SysCallMgr_InitSysCallRespData(&sc, d->svc->router, str_name, &req,
                                           sDCtrl_SetEventDestination_callDataComposeFunc, &resp,
                                           sDCtrl_SetEventDestination_respDataDecompFunc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(d->owner, msg_initFailed);
        } else {
            ret = SysCallMgr_Send(d->sysCallMgr, &sc, 10);
            if (ret != 0) {
                if (ret == 4)
                    CDispatcher_SendError2Router(d->owner, msg_timeout);
                else
                    CDispatcher_SendError2Router(d->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
