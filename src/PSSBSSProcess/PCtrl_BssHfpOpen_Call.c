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

struct HfpOpen_resp {
    void *owner;
    int handle;
    int error;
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
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PCtrl_BssHfpError_fromStr(const char *s, void *out) __asm__("FUN_081495a4");
int sPCtrl_BssHfpOpen_respDataDecompFunc(void *gcf, struct HfpOpen_resp *resp) __asm__("FUN_08143fc8");
int PCtrl_BssHfpOpen_Call(struct PCtrl *p, int *pSvcHandle) __asm__("FUN_08143ed8");

extern const char msg_hoSvcHandle[] __asm__("s_0833a810");
extern const char str_hfpOpen[] __asm__("s_0833a84c");
extern const char msg_hoInitFailed[] __asm__("s_0833a85c");
extern const char msg_hoCallFailed[] __asm__("s_0833a8ac");
extern const char msg_hoTimeout[] __asm__("s_0833a8e8");
extern const char msg_hoSendFailed[] __asm__("s_0833a924");
extern const char msg_hoDecompBadGcf[] __asm__("s_0833a968");
extern const char id_error[] __asm__("s_0833a9b4");
extern const char msg_hoErrorFailed[] __asm__("s_0833a9bc");
extern const char msg_hoResultIdFailed[] __asm__("s_0833aa1c");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char msg_hoHandleFailed[] __asm__("s_0833aa7c");

int PCtrl_BssHfpOpen_Call(struct PCtrl *p, int *pSvcHandle)
{
    struct HfpOpen_resp resp;
    struct SysCallResp sc = {0};
    int ret = 1;

    if (p != 0) {
        if (pSvcHandle == 0)
            CDispatcher_SendError2Router(p->owner, msg_hoSvcHandle);
        else {
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            resp.owner = p->owner;
            resp.handle = -1;
            resp.error = 4;
            if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, str_hfpOpen, 0,
                                               0, &resp,
                                               sPCtrl_BssHfpOpen_respDataDecompFunc) != 0)
                CDispatcher_SendError2Router(p->owner, msg_hoInitFailed);
            else {
                switch (SysCallMgr_Send(p->sysCallMgr, &sc, 10)) {
                case 0:
                    if (resp.error == 0) {
                        ret = 0;
                        *pSvcHandle = resp.handle;
                    } else
                        CDispatcher_SendError2Router(p->owner, msg_hoCallFailed);
                    break;
                case 4:
                    CDispatcher_SendError2Router(p->owner, msg_hoTimeout);
                    break;
                default:
                    CDispatcher_SendError2Router(p->owner, msg_hoSendFailed);
                }
            }
        }
    }
    return ret;
}

int sPCtrl_BssHfpOpen_respDataDecompFunc(void *gcf, struct HfpOpen_resp *resp)
{
    int busy;
    const char *ident;
    int *handle = 0;
    int ret = 0;

    ident = 0;
    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_hoDecompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_hoErrorFailed);
    } else if (PCtrl_BssHfpError_fromStr(ident, &resp->error) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_hoResultIdFailed);
    } else if (GCFStruct_GetInteger(gcf, id_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_hoHandleFailed);
    } else {
        resp->handle = *handle;
        asm volatile ("" : : "r" (busy));
    }
    return ret;
}
