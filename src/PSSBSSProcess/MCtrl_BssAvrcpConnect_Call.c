/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[0x170];
    int avrcpHandle;
    char pad174[0x184 - 0x174];
    int f184;
    char pad188[4];
    char addr[0x14];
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

struct AvrcpConnect_req {
    void *owner;
    char *addr;
    int localChannelRole;
};

struct AvrcpConnect_resp {
    void *owner;
    int handle;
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
int sMCtrl_BssAvrcpConnect_callDataComposeFunc(void *gcf, struct AvrcpConnect_req *req) __asm__("FUN_0822d23c");
int sMCtrl_BssAvrcpConnect_respDataDecompFunc(void *gcf, struct AvrcpConnect_resp *resp) __asm__("FUN_0822d2f0");
int MCtrl_BssAvrcpConnect_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822d128");

extern const char msg_badInst[] __asm__("s_083967cc");
extern const char str_name[] __asm__("s_0839680c");
extern const char msg_initFailed[] __asm__("s_08396820");
extern const char msg_callFailed[] __asm__("s_08396878");
extern const char msg_timeout[] __asm__("s_083968bc");
extern const char msg_sendFailed[] __asm__("s_08396904");

int MCtrl_BssAvrcpConnect_Call(struct MCtrl *m, struct MCtrl_inst *inst)
{
    int ret = 1;
    struct AvrcpConnect_req req;
    struct AvrcpConnect_resp resp;
    struct SysCallResp sc = {0};

    if (m != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(m->owner, msg_badInst);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = m->owner;
            req.addr = inst->addr;
            req.localChannelRole = inst->f184;
            resp.owner = m->owner;
            resp.result = ret;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_name, &req,
                                               sMCtrl_BssAvrcpConnect_callDataComposeFunc, &resp,
                                               sMCtrl_BssAvrcpConnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 60)) {
                case 0:
                    if (resp.result != 0)
                        CDispatcher_SendError2Router(m->owner, msg_callFailed);
                    else {
                        inst->avrcpHandle = resp.handle;
                        ret = 0;
                    }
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
