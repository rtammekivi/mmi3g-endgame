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

struct SysCallResp {
    char data[0x18];
};

struct SimServiceConnect_resp {
    void *owner;
    int result;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_GetSimServiceResultID(const char *s, int *out) __asm__("FUN_08149844");
int sPCtrl_SIMServiceConnect_respDataDecompFunc(void *gcf, struct SimServiceConnect_resp *resp) __asm__("FUN_08146854");
int PCtrl_SimServiceConnect_Call(struct PCtrl *p, void *pInstData) __asm__("FUN_0814676c");

extern const char msg_badInst[] __asm__("s_0833dc30");
extern const char str_simServiceConnect[] __asm__("s_0833dc70");
extern const char msg_initFailed[] __asm__("s_0833dc84");
extern const char msg_callFailed[] __asm__("s_0833dcdc");
extern const char msg_timeout[] __asm__("s_0833dd30");
extern const char msg_sendFailed[] __asm__("s_0833dd84");
extern const char msg_decompBadGcf[] __asm__("s_0833ddcc");
extern const char id_result[] __asm__("s_0833b794");
extern const char msg_resultFailed[] __asm__("s_0833de20");
extern const char msg_resultIdFailed[] __asm__("s_0833de88");

int PCtrl_SimServiceConnect_Call(struct PCtrl *p, void *pInstData)
{
    struct SysCallResp sc = {0};
    struct SimServiceConnect_resp resp;
    int ret = 1;

    if (p != 0) {
        if (pInstData == 0)
            CDispatcher_SendError2Router(p->owner, msg_badInst);
        else {
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            resp.owner = p->owner;
            resp.result = 2;
            if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, str_simServiceConnect, 0,
                                               0, &resp,
                                               sPCtrl_SIMServiceConnect_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_initFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 130)) {
                case 0:
                    if (resp.result != 0)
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

int sPCtrl_SIMServiceConnect_respDataDecompFunc(void *gcf, struct SimServiceConnect_resp *resp)
{
    int ret = 0;
    int busy;
    const char *ident = 0;

    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_decompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultFailed);
    } else if (PCtrl_GetSimServiceResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
