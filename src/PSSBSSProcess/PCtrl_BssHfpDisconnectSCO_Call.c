/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_svc {
    int f0;
    void *router;
};

struct PCtrl {
    void *owner;
    struct PCtrl_svc *svc;
    char pad8[0x1c - 8];
    void *sysCallMgr;
};

struct PCtrl_inst;

struct HfpDisconnectSCO_req {
    int handle;
};

struct HfpDisconnectSCO_resp {
    int error;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_BssHfpError_fromStr(const char *s, void *out) __asm__("FUN_081495a4");
int sPCtrl_BssHfpDisconnectSCO_callDataComposeFunc(void *gcf, struct HfpDisconnectSCO_req *req) __asm__("FUN_08145684");
int sPCtrl_BssHfpDisconnectSCO_respDataDecompFunc(void *gcf, struct HfpDisconnectSCO_resp *resp) __asm__("FUN_081456c0");
int PCtrl_BssHfpDisconnectSCO_Call(struct PCtrl *p, struct PCtrl_inst *inst, int *handle) __asm__("FUN_081455a4");

extern const char msg_badInst[] __asm__("s_0833c640");
extern const char str_hfpDisconnectSCO[] __asm__("s_0833c684");
extern const char msg_initFailed[] __asm__("s_0833c69c");
extern const char msg_callFailed[] __asm__("s_0833c6f8");
extern const char msg_timeout[] __asm__("s_0833c744");
extern const char msg_sendFailed[] __asm__("s_0833c794");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char id_error[] __asm__("s_0833a9b4");

int PCtrl_BssHfpDisconnectSCO_Call(struct PCtrl *p, struct PCtrl_inst *inst, int *handle)
{
    struct SysCallResp sc = {0};
    struct HfpDisconnectSCO_resp resp;
    struct HfpDisconnectSCO_req req;
    int ret = 1;

    if (p != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(p->owner, msg_badInst);
        else {
            req.handle = *handle;
            resp.error = 4;
            if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, str_hfpDisconnectSCO, &req,
                                               sPCtrl_BssHfpDisconnectSCO_callDataComposeFunc, &resp,
                                               sPCtrl_BssHfpDisconnectSCO_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 30)) {
                case 0:
                    if (resp.error != 0)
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

int sPCtrl_BssHfpDisconnectSCO_callDataComposeFunc(void *gcf, struct HfpDisconnectSCO_req *arg)
{
    struct HfpDisconnectSCO_req *req = arg;
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0)
        ret = 1;
    return ret;
}

int sPCtrl_BssHfpDisconnectSCO_respDataDecompFunc(void *gcf, struct HfpDisconnectSCO_resp *resp)
{
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0)
        ret = 1;
    else if (PCtrl_BssHfpError_fromStr(ident, resp) != 0)
        ret = 1;
    return ret;
}
