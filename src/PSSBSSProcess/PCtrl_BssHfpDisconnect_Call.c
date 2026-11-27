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

struct PCtrl_inst {
    char pad0[0x138];
    char address[1];
};

struct HfpDisconnect_req {
    char *address;
    int handle;
};

struct HfpDisconnect_resp {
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
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_BssHfpError_fromStr(const char *s, void *out) __asm__("FUN_081495a4");
int sPCtrl_BssHfpDisconnect_callDataComposeFunc(void *gcf, struct HfpDisconnect_req *req) __asm__("FUN_08145030");
int sPCtrl_BssHfpDisconnect_respDataDecompFunc(void *gcf, struct HfpDisconnect_resp *resp) __asm__("FUN_0814508c");
int PCtrl_BssHfpDisconnect_Call(struct PCtrl *p, struct PCtrl_inst *inst, int *handle) __asm__("FUN_08144f48");

extern const char msg_badInst[] __asm__("s_0833c0ec");
extern const char str_hfpDisconnect[] __asm__("s_0833c12c");
extern const char msg_initFailed[] __asm__("s_0833c140");
extern const char msg_callFailed[] __asm__("s_0833c198");
extern const char msg_timeout[] __asm__("s_0833c1e0");
extern const char msg_sendFailed[] __asm__("s_0833c228");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char id_address[] __asm__("s_0833aed8");
extern const char id_error[] __asm__("s_0833a9b4");

int PCtrl_BssHfpDisconnect_Call(struct PCtrl *p, struct PCtrl_inst *inst, int *handle)
{
    struct SysCallResp sc = {0};
    struct HfpDisconnect_req req;
    struct HfpDisconnect_resp resp;
    int ret = 1;

    if (p != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(p->owner, msg_badInst);
        else {
            req.handle = *handle;
            req.address = inst->address;
            resp.error = 4;
            if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, str_hfpDisconnect, &req,
                                               sPCtrl_BssHfpDisconnect_callDataComposeFunc, &resp,
                                               sPCtrl_BssHfpDisconnect_respDataDecompFunc) != 0)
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

int sPCtrl_BssHfpDisconnect_callDataComposeFunc(void *gcf, struct HfpDisconnect_req *arg)
{
    struct HfpDisconnect_req *req = arg;
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0)
        ret = 1;
    else if (GCFStruct_AppendStringFV(gcf, id_address, req->address) != 0)
        ret = 1;
    return ret;
}

int sPCtrl_BssHfpDisconnect_respDataDecompFunc(void *gcf, struct HfpDisconnect_resp *resp)
{
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (*(int *)gcf != 2)
        ret = 1;
    else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0)
        ret = 1;
    else if (PCtrl_BssHfpError_fromStr(ident, resp) != 0)
        ret = 1;
    return ret;
}
