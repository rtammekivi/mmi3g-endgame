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
    char pad10c[0x128 - 0x10c];
    int f128;
};

struct DunGWOpen_req {
    void *owner;
    int terminalHandle;
    char *terminalReadCallName;
    char *terminalWriteCallName;
    int gwHandle;
    char *gwReadCallName;
    char *gwWriteCallName;
};

struct DunGWOpen_resp {
    void *owner;
    int result;
};

struct SysCallResp {
    char data[0x18];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_GetDunGWResultID(const char *s, int *out) __asm__("FUN_0814987c");
int sPCtrl_DunGWOpen_callDataComposeFunc(void *gcf, struct DunGWOpen_req *req) __asm__("FUN_08148d90");
int sPCtrl_DunGWOpen_respDataDecompFunc(void *gcf, struct DunGWOpen_resp *resp) __asm__("FUN_08148e98");
int PCtrl_DunGWOpen_Call(struct PCtrl *p, const char *pDunGWCompName, struct PCtrl_inst *pTerminalInstData,
                         struct PCtrl_inst *pGWInstData) __asm__("FUN_08148bb0");

extern const char str_empty[] __asm__("d_0833b0af+1");
extern const char msg_goCompName[] __asm__("s_08340f60");
extern const char msg_goTerminal[] __asm__("s_08340f9c");
extern const char msg_goTerminalCfg[] __asm__("s_08340fdc");
extern const char msg_goGW[] __asm__("s_08341028");
extern const char msg_goGWCfg[] __asm__("s_08341064");
extern const char str_open[] __asm__("s_0833b16c");
extern const char msg_goTooLong[] __asm__("s_083410ac");
extern const char msg_goInitFailed[] __asm__("s_083410e0");
extern const char msg_goCallFailed[] __asm__("s_08341130");
extern const char msg_goTimeout[] __asm__("s_0834116c");
extern const char msg_goSendFailed[] __asm__("s_083411a8");
extern const char msg_goComposeBadGcf[] __asm__("s_083411e8");
extern const char id_terminal_handle[] __asm__("s_08341234");
extern const char msg_goTerminalHandle[] __asm__("s_08341244");
extern const char id_terminal_read_call_name[] __asm__("s_083412ac");
extern const char msg_goTerminalRead[] __asm__("s_083412c4");
extern const char id_terminal_write_call_name[] __asm__("s_08341334");
extern const char msg_goTerminalWrite[] __asm__("s_08341350");
extern const char id_gw_handle[] __asm__("s_083413c4");
extern const char msg_goGWHandle[] __asm__("s_083413d0");
extern const char id_gw_read_call_name[] __asm__("s_08341430");
extern const char msg_goGWRead[] __asm__("s_08341444");
extern const char id_gw_write_call_name[] __asm__("s_083414b0");
extern const char msg_goGWWrite[] __asm__("s_083414c4");
extern const char msg_goDecompBadGcf[] __asm__("s_08341530");
extern const char id_result[] __asm__("s_0833b794");
extern const char msg_goResultFailed[] __asm__("s_0834157c");
extern const char msg_goResultIdFailed[] __asm__("s_083415dc");

int PCtrl_DunGWOpen_Call(struct PCtrl *p, const char *pDunGWCompName, struct PCtrl_inst *pTerminalInstData,
                         struct PCtrl_inst *pGWInstData)
{
    struct DunGWOpen_req req;
    struct SysCallResp sc;
    char name[64];
    struct DunGWOpen_resp resp;
    int ret = 1;

    memset(&sc, 0, sizeof(sc));
    name[0] = str_empty[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (p != 0) {
        if (pDunGWCompName == 0)
            CDispatcher_SendError2Router(p->owner, msg_goCompName);
        else if (pTerminalInstData == 0)
            CDispatcher_SendError2Router(p->owner, msg_goTerminal);
        else if (pTerminalInstData->pServiceCfg == 0)
            CDispatcher_SendError2Router(p->owner, msg_goTerminalCfg);
        else if (pGWInstData == 0)
            CDispatcher_SendError2Router(p->owner, msg_goGW);
        else if (pGWInstData->pServiceCfg == 0)
            CDispatcher_SendError2Router(p->owner, msg_goGWCfg);
        else {
            StarRec_PAL_memset(&req, 0, sizeof(req));
            StarRec_PAL_memset(&resp, 0, sizeof(resp));
            req.owner = p->owner;
            req.terminalHandle = pTerminalInstData->handle;
            req.terminalReadCallName = pTerminalInstData->pServiceCfg->readCallName;
            req.terminalWriteCallName = pTerminalInstData->pServiceCfg->writeCallName;
            req.gwHandle = pTerminalInstData->f128;
            req.gwReadCallName = pGWInstData->pServiceCfg->readCallName;
            req.gwWriteCallName = pGWInstData->pServiceCfg->writeCallName;
            resp.owner = p->owner;
            resp.result = 2;
            if (StarRec_PAL_strlen(pDunGWCompName) + StarRec_PAL_strlen(str_open) > 63)
                CDispatcher_SendError2Router(p->owner, msg_goTooLong);
            else {
                StarRec_PAL_strcpy(name, pDunGWCompName);
                StarRec_PAL_strcat(name, str_open);
                if (SysCallMgr_InitSysCallRespData(&sc, p->svc->router, name, &req,
                                                   sPCtrl_DunGWOpen_callDataComposeFunc, &resp,
                                                   sPCtrl_DunGWOpen_respDataDecompFunc) != 0)
                    CDispatcher_SendError2Router(p->owner, msg_goInitFailed);
                else {
                    switch (SysCallMgr_Send(p->sysCallMgr, &sc, 60)) {
                    case 0:
                        if (resp.result == 0)
                            ret = 0;
                        else
                            CDispatcher_SendError2Router(p->owner, msg_goCallFailed);
                        break;
                    case 4:
                        CDispatcher_SendError2Router(p->owner, msg_goTimeout);
                        break;
                    default:
                        CDispatcher_SendError2Router(p->owner, msg_goSendFailed);
                    }
                }
            }
        }
    }
    return ret;
}

int sPCtrl_DunGWOpen_callDataComposeFunc(void *gcf, struct DunGWOpen_req *req)
{
    int busy;
    int ret = 0;

    asm ("" : "=r" (busy));
    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_goComposeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_terminal_handle, req->terminalHandle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_goTerminalHandle);
    } else if (GCFStruct_AppendStringFV(gcf, id_terminal_read_call_name, req->terminalReadCallName) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_goTerminalRead);
    } else if (GCFStruct_AppendStringFV(gcf, id_terminal_write_call_name, req->terminalWriteCallName) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_goTerminalWrite);
    } else if (GCFStruct_AppendIntFV(gcf, id_gw_handle, req->gwHandle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_goGWHandle);
    } else if (GCFStruct_AppendStringFV(gcf, id_gw_read_call_name, req->gwReadCallName) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_goGWRead);
    } else if (GCFStruct_AppendStringFV(gcf, id_gw_write_call_name, req->gwWriteCallName) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_goGWWrite);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}

int sPCtrl_DunGWOpen_respDataDecompFunc(void *gcf, struct DunGWOpen_resp *resp)
{
    int busy;
    const char *ident;
    int ret = 0;

    ident = 0;
    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_goDecompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_goResultFailed);
    } else if (PCtrl_GetDunGWResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_goResultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
