/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[0x90];
    char audioConf[0x16c - 0x90];
    int a2dpHandle;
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

struct A2dpStartAccept_req {
    void *owner;
    int handle;
    char *audioConf;
};

struct A2dpStartAccept_resp {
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
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int MCtrl_GetBssA2dpResultID(const char *s, int *out) __asm__("FUN_081fb850");
int MCtrl_GetBssA2dpReasonID(const char *s, int *out) __asm__("FUN_081fb86c");
int sMCtrl_BssA2dpStartAccept_callDataComposeFunc(void *gcf, struct A2dpStartAccept_req *req) __asm__("FUN_0822bfb0");
int sMCtrl_BssA2dpStartAccept_respDataDecompFunc(void *gcf, struct A2dpStartAccept_resp *resp) __asm__("FUN_0822c040");
int MCtrl_BssA2dpStartAccept_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822be9c");

extern const char msg_badInst[] __asm__("s_08393e10");
extern const char str_name[] __asm__("s_08393e50");
extern const char msg_initFailed[] __asm__("s_08393e68");
extern const char msg_callFailed[] __asm__("s_08393ec0");
extern const char msg_timeout[] __asm__("s_08393f0c");
extern const char msg_sendFailed[] __asm__("s_08393f58");
extern const char msg_composeBadGcf[] __asm__("s_08393fa4");
extern const char id_handle[] __asm__("s_08392f04");
extern const char msg_handleFailed[] __asm__("s_08393ffc");
extern const char id_audioConf[] __asm__("s_08392cb0");
extern const char msg_audioConfFailed[] __asm__("s_083939a8");
extern const char msg_decompBadGcf[] __asm__("s_08394064");
extern const char id_result[] __asm__("s_08392d70");
extern const char msg_resultFailed[] __asm__("s_083940b8");
extern const char msg_resultIdFailed[] __asm__("s_08394120");
extern const char id_reason[] __asm__("s_08392e3c");
extern const char msg_reasonFailed[] __asm__("s_08394184");
extern const char msg_reasonIdFailed[] __asm__("s_083941e8");

int MCtrl_BssA2dpStartAccept_Call(struct MCtrl *m, struct MCtrl_inst *inst)
{
    int ret = 1;
    struct A2dpStartAccept_req req;
    struct A2dpStartAccept_resp resp;
    struct SysCallResp sc = {0};

    if (m != 0) {
        if (inst == 0)
            CDispatcher_SendError2Router(m->owner, msg_badInst);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = m->owner;
            req.handle = inst->a2dpHandle;
            req.audioConf = inst->audioConf;
            resp.owner = m->owner;
            resp.result = ret;
            resp.reason = 0;
            if (SysCallMgr_InitSysCallRespData(&sc, m->svc->router, str_name, &req,
                                               sMCtrl_BssA2dpStartAccept_callDataComposeFunc, &resp,
                                               sMCtrl_BssA2dpStartAccept_respDataDecompFunc) != 0)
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
