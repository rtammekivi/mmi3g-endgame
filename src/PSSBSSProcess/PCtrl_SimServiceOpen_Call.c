/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_svc {
    int f0;
    void *router;
};

struct PCtrl {
    void *owner;
    int svc;
    char pad8[0x1c - 8];
    void *sysCallMgr;
};

struct PCtrl_svcCfg {
    int type;
    char *readCallName;
    char *writeCallName;
};

struct PCtrl_inst {
    int f0;
    char name[0x40];
    char pad44[0xb8 - 0x44];
    struct PCtrl_svcCfg *pServiceCfg;
    char padbc[0x108 - 0xbc];
    int handle;
    char pad10c[0x118 - 0x10c];
    int dlci;
    char pad11c[0x128 - 0x11c];
    int nadHandle;
};

struct SimServiceOpen_req {
    void *owner;
    int sap_handle;
    char *sap_read_name;
    char *sap_write_name;
    int nad_handle;
    int dlci;
    char *nad_phone_name;
    char *nad_read_name;
    char *nad_write_name;
};

struct SimServiceOpen_resp {
    void *owner;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int sPCtrl_SimServiceOpen_callDataComposeFunc(void *gcf, struct SimServiceOpen_req *req) __asm__("FUN_08146438");
int sPCtrl_SimServiceOpen_respDataDecompFunc(void *gcf, struct SimServiceOpen_resp *resp) __asm__("FUN_08146568");
int PCtrl_SimServiceOpen_Call(struct PCtrl *p, struct PCtrl_inst *pInstData, struct PCtrl_inst *pPhone) __asm__("FUN_081462fc");

extern const char msg_badInst[] __asm__("s_0833d350");
extern const char str_simServiceOpen[] __asm__("s_0833d38c");
extern const char msg_initFailed[] __asm__("s_0833d39c");
extern const char msg_callFailed[] __asm__("s_0833d3f0");
extern const char msg_timeout[] __asm__("s_0833d434");
extern const char msg_sendFailed[] __asm__("s_0833d478");

int PCtrl_SimServiceOpen_Call(struct PCtrl *p, struct PCtrl_inst *const pInstData, struct PCtrl_inst *const pPhone)
{
    struct SimServiceOpen_req req;
    struct SysCallResp sc = {0};
    struct SimServiceOpen_resp resp;
    int ret = 1;

    if (p != 0) {
        if (pInstData == 0)
            goto bad;
        if (pPhone == 0) {
bad:
            CDispatcher_SendError2Router(p->owner, msg_badInst);
        } else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = p->owner;
            req.sap_handle = pInstData->handle;
            req.sap_read_name = pInstData->pServiceCfg->readCallName;
            req.sap_write_name = pInstData->pServiceCfg->writeCallName;
            req.nad_handle = pInstData->nadHandle;
            req.dlci = pInstData->dlci;
            req.nad_phone_name = pPhone->name;
            req.nad_read_name = pPhone->pServiceCfg->readCallName;
            req.nad_write_name = pPhone->pServiceCfg->writeCallName;
            resp.owner = p->owner;
            resp.result = 2;
            if (SysCallMgr_InitSysCallRespData(&sc, ((struct PCtrl_svc *)p->svc)->router, str_simServiceOpen,
                                               &req,
                                               sPCtrl_SimServiceOpen_callDataComposeFunc, &resp,
                                               sPCtrl_SimServiceOpen_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 60)) {
                case 0:
                    if (resp.result == 0)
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
    }
    return ret;
}
