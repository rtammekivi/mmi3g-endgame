/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[0x4c];
    int f4c;
    char pad50[0x90 - 0x50];
    char f90[0xd4 - 0x90];
    char codec[0x40];
    char pad114[0x16c - 0x114];
    int a2dpHandle;
    char pad170[0x17c - 0x170];
    int f17c;
    int f180;
    char pad184[0x18c - 0x184];
    char addr[0x1a0 - 0x18c];
};

struct MCtrl_svc {
    int f0;
    void *router;
};

struct MCtrl {
    void *owner;
    struct MCtrl_svc *svc;
    char pad8[0x18 - 8];
    void *sysCallMgr;
};

struct A2dpConnect_req {
    void *owner;
    char *remoteAddr;
    int localStreamRole;
    int codecType;
    char *audioConf;
};

struct A2dpConnect_resp {
    void *owner;
    int handle;
    char codec[0x40];
    char pad48[0x88 - 0x48];
    int f17c;
    int status;
    int pad90;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08048c40");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sMCtrl_BssA2dpConnect_callDataComposeFunc(void *gcf, struct A2dpConnect_req *req) __asm__("FUN_0822b528");
int sMCtrl_BssA2dpConnect_respDataDecompFunc(void *gcf, struct A2dpConnect_resp *resp) __asm__("FUN_0822b61c");
int MCtrl_BssA2dpConnect_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822b3cc");

extern const char msg_badInst[] __asm__("s_08392924");
extern const char str_connect[] __asm__("s_08392960");
extern const char msg_initFailed[] __asm__("s_08392974");
extern const char msg_callFailed[] __asm__("s_083929c8");
extern const char msg_timeout[] __asm__("s_08392a0c");
extern const char msg_sendFailed[] __asm__("s_08392a50");

int MCtrl_BssA2dpConnect_Call(struct MCtrl *m, struct MCtrl_inst *inst)
{
    int ret = 1;
    struct A2dpConnect_req req;
    struct A2dpConnect_resp resp;
    struct SysCallResp sc = {0};
    int r;

    if (m != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(m->owner, msg_badInst);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = m->owner;
            req.remoteAddr = inst->addr;
            req.localStreamRole = inst->f180;
            req.codecType = inst->f4c;
            req.audioConf = inst->f90;
            resp.owner = m->owner;
            resp.status = ret;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_connect, &req,
                                               sMCtrl_BssA2dpConnect_callDataComposeFunc, &resp,
                                               sMCtrl_BssA2dpConnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            else {
                r = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
                switch (r) {
                case 0:
                    if (resp.status != 0)
                        CDispatcher_SendError2Router(m->owner, msg_callFailed);
                    else {
                        inst->a2dpHandle = resp.handle;
                        inst->f17c = resp.f17c;
                        StarRec_PAL_memcpy(inst->codec, resp.codec, sizeof(resp.codec));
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
