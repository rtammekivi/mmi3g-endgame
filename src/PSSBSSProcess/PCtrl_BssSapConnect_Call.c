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
    char pad0[0x108];
    int sapHandle;
    char pad10c[0x138 - 0x10c];
    char address[1];
};

struct SapConnect_req {
    char *address;
};

struct SapConnect_resp {
    int result;
    int handle;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PCtrl_BssSapResult_fromStr(const char *s, void *out) __asm__("FUN_081495dc");
int sPCtrl_BssSapConnect_callDataComposeFunc(void *gcf, struct SapConnect_req *req) __asm__("FUN_081460c4");
int sPCtrl_BssSapConnect_respDataDecompFunc(void *gcf, struct SapConnect_resp *resp) __asm__("FUN_08146100");
int PCtrl_BssSapConnect_Call(struct PCtrl *p, struct PCtrl_inst *inst, int *result) __asm__("FUN_08145fe4");

extern const char msg_badInst[] __asm__("s_0833d0a4");
extern const char str_sapConnect[] __asm__("s_0833d0e0");
extern const char msg_initFailed[] __asm__("s_0833d0f0");
extern const char msg_timeout[] __asm__("s_0833d144");
extern const char msg_sendFailed[] __asm__("s_0833d188");
extern const char id_address[] __asm__("s_0833aed8");
extern const char id_result[] __asm__("s_0833b794");
extern const char id_handle[] __asm__("s_0833aa74");

int PCtrl_BssSapConnect_Call(struct PCtrl *p, struct PCtrl_inst *inst, int *result)
{
    struct SysCallResp sc = {0};
    struct SapConnect_resp resp;
    struct SapConnect_req req;
    int ret = 1;

    if (p != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(p->owner, msg_badInst);
        else {
            req.address = inst->address;
            resp.result = 3;
            if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, str_sapConnect, &req,
                                               sPCtrl_BssSapConnect_callDataComposeFunc, &resp,
                                               sPCtrl_BssSapConnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 120)) {
                case 0:
                    ret = 0;
                    *result = resp.result;
                    inst->sapHandle = resp.handle;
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

int sPCtrl_BssSapConnect_callDataComposeFunc(void *gcf, struct SapConnect_req *req)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_address, req->address) != 0)
        ret = 1;
    return ret;
}

int sPCtrl_BssSapConnect_respDataDecompFunc(void *g, struct SapConnect_resp *r)
{
    register struct SapConnect_resp *resp asm("r8") = r;
    void *gcf = g;
    const char *ident;
    int *handle = 0;
    int ret = 0;
    int busy;

    ident = 0;
    asm ("" : "=r" (busy));

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0)
        ret = 1;
    else if (PCtrl_BssSapResult_fromStr(ident, resp) != 0)
        ret = 1;
    else if (GCFStruct_GetInteger(gcf, id_handle, &handle) != 0)
        ret = 1;
    else
        resp->handle = *handle;
    asm volatile ("" : : "r" (busy));
    return ret;
}
