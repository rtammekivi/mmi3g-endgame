/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[0x16c];
    int handle;
};

struct MCtrl_svc {
    int f0;
    const char *router;
};

struct MCtrl {
    void *owner;
    struct MCtrl_svc *svc;
    char pad8[0x18 - 8];
    void *sysCallMgr;
};

struct A2dpDisconnect_req {
    void *owner;
    int handle;
};

struct A2dpDisconnect_resp {
    void *owner;
    int result;
    int reason;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sMCtrl_BssA2dpDisconnect_callDataComposeFunc(void *gcf, struct A2dpDisconnect_req *req) __asm__("FUN_0822c8f8");
int sMCtrl_BssA2dpDisconnect_respDataDecompFunc(void *gcf, struct A2dpDisconnect_resp *resp) __asm__("FUN_0822c960");
int MCtrl_BssA2dpDisconnect_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822c7f0");

extern const char msg_badInst[] __asm__("s_083956f0");
extern const char str_name[] __asm__("s_08395730");
extern const char msg_initFailed[] __asm__("s_08395744");
extern const char msg_callFailed[] __asm__("s_0839579c");
extern const char msg_timeout[] __asm__("s_083957e4");
extern const char msg_sendFailed[] __asm__("s_08395830");

int MCtrl_BssA2dpDisconnect_Call(struct MCtrl *m, struct MCtrl_inst *inst)
{
    int ret = 1;
    struct A2dpDisconnect_resp resp;
    struct SysCallResp sc = {0};
    struct A2dpDisconnect_req req;

    if (m != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(m->owner, msg_badInst);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = m->owner;
            req.handle = inst->handle;
            resp.owner = m->owner;
            resp.result = ret;
            resp.reason = 0;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_name, &req,
                                               sMCtrl_BssA2dpDisconnect_callDataComposeFunc, &resp,
                                               sMCtrl_BssA2dpDisconnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 60)) {
                case 0:
                    if (resp.result != 0)
                        CDispatcher_SendError2Router(m->owner, msg_callFailed);
                    else
                        ret = 0;
                    break;
                case 4:
                    CDispatcher_SendError2Router(m->owner, msg_timeout);
                    break;
                default:
                    CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                }
            }
        }
    }
    return ret;
}
