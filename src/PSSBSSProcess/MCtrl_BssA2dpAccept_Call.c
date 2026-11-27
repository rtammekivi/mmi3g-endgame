/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[0x40];
    struct MCtrl_codec {
        char pad0[12];
        int type;
    } codec;
    char pad50[0x90 - 0x50];
    char f90[0x16c - 0x90];
    int a2dpHandle;
    char pad170[0x17c - 0x170];
    int f17c;
    int f180;
    char pad184[0x18c - 0x184];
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

struct A2dpAccept_req {
    void *owner;
    char *remoteAddr;
    int localStreamRole;
    char *audioConf;
};

struct A2dpAccept_resp {
    void *owner;
    int handle;
    int type;
    char feature[0x40];
    int output;
    int result;
    int reason;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sMCtrl_BssA2dpAccept_callDataComposeFunc(void *gcf, struct A2dpAccept_req *req) __asm__("FUN_0822bc04");
int sMCtrl_BssA2dpAccept_respDataDecompFunc(void *gcf, struct A2dpAccept_resp *resp) __asm__("FUN_0822bcd8");
int MCtrl_BssA2dpAccept_Call(struct MCtrl *m, struct MCtrl_inst *inst, int *reason) __asm__("FUN_0822ba94");

extern const char msg_badInst[] __asm__("s_08393668");
extern const char str_name[] __asm__("s_083936a4");
extern const char msg_initFailed[] __asm__("s_083936b4");
extern const char msg_callFailed[] __asm__("s_08393708");
extern const char msg_rejected[] __asm__("s_08393748");
extern const char msg_timeout[] __asm__("s_08393798");
extern const char msg_sendFailed[] __asm__("s_083937dc");

int MCtrl_BssA2dpAccept_Call(struct MCtrl *m, struct MCtrl_inst *inst, int *reason)
{
    int ret = 1;
    struct A2dpAccept_req req;
    struct A2dpAccept_resp resp;
    struct SysCallResp sc = {0};

    if (m != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(m->owner, msg_badInst);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = m->owner;
            req.remoteAddr = inst->addr;
            req.localStreamRole = inst->f180;
            req.audioConf = inst->f90;
            resp.owner = m->owner;
            resp.result = ret;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_name, &req,
                                               sMCtrl_BssA2dpAccept_callDataComposeFunc, &resp,
                                               sMCtrl_BssA2dpAccept_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(m->sysCallMgr, &sc, 60)) {
                case 0:
                    if (resp.result != 0) {
                        *reason = resp.reason;
                        if (resp.reason != 5)
                            CDispatcher_SendError2Router(m->owner, msg_callFailed);
                        else
                            CDispatcher_SendInfo2Router(m->owner, msg_rejected);
                    } else {
                        struct MCtrl_codec *codec = &inst->codec;

                        inst->a2dpHandle = resp.handle;
                        inst->f17c = resp.output;
                        codec->type = resp.type;
                        *reason = resp.reason;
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
